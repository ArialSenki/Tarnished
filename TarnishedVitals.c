#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include <stdarg.h>
#include <errno.h>
#include "vitals_core.h"

#if defined(TV_HUD_ONLY) && defined(TV_VITALS_ONLY)
#error Build one standalone mod at a time.
#endif

#if defined(TV_HUD_ONLY)
#define MOD_INI_NAME L"TarnishedHUD.ini"
#define MOD_LOG_NAME L"TarnishedHUD.log"
#define MOD_BANNER "Tarnished HUD 0.4.0 preview. Read INI once; restart game after edits."
#else
#define MOD_INI_NAME L"TarnishedVitals.ini"
#define MOD_LOG_NAME L"TarnishedVitals.log"
#if defined(TV_VITALS_ONLY)
#define MOD_BANNER "Tarnished Vitals 0.4.0 preview (resources only). Read INI once; restart game after edits."
#else
#define MOD_BANNER "Tarnished Vitals 0.3.13 experimental. Read INI once; restart game after edits."
#endif
#endif

/* Target: Windows executable FileVersion 2.7.1.0. */
#define WORLD_RVA 0x3D69FF8u
#define DEBUG_RVA 0x3D6A210u
#define PLAYER_OFFSET 0x1E508u
#define SOLO_IMP_VTABLE_RVA 0x02BB84C8u
#define SOLO_IMP_COL_RVA 0x033603A8u
#define SOLO_IMP_TYPE_RVA 0x03D03BC8u
#define SOLO_INSTANCE_SLOT_RVA 0x03D85F58u
#define SOLO_SLOT_STORE_RVA 0x00D220F2u
static HMODULE own_module;
static wchar_t ini_path[32768], log_path[32768];
static ResourceConfig config[3];
typedef struct {
    int enabled, fit_screen, resource_enabled[3], fixed_width[3], custom_limit[3];
    double width[3];
} BarConfig;
typedef struct { uintptr_t row, player_data; int initialized, vanilla[3], baseline_maximum[3]; } BarState;
static BarConfig bar_config;
#if !defined(TV_HUD_ONLY)
static const wchar_t *sections[3] = {L"Health", L"FP", L"Stamina"};
#endif
#if !defined(TV_VITALS_ONLY)
static const wchar_t *bar_enabled_keys[3] = {L"HPEnabled", L"FPEnabled", L"StaminaEnabled"};
static const wchar_t *bar_fixed_keys[3] = {L"HPFixedWidth", L"FPFixedWidth", L"StaminaFixedWidth"};
static const wchar_t *bar_width_keys[3] = {L"HPWidth", L"FPWidth", L"StaminaWidth"};
static const wchar_t *bar_limit_keys[3] = {L"HPVanillaLimit", L"FPVanillaLimit", L"StaminaVanillaLimit"};
#endif
static const size_t current_offsets[3] = {0x138, 0x148, 0x154};
static const size_t maximum_offsets[3] = {0x13C, 0x14C, 0x158};
static const size_t base_offsets[3] = {0x144, 0x150, 0x15C};

static void log_line(const char *format, ...) {
    FILE *f = _wfopen(log_path, L"a");
    if (!f) return;
    SYSTEMTIME t; GetLocalTime(&t);
    fprintf(f, "%04u-%02u-%02u %02u:%02u:%02u ", t.wYear,t.wMonth,t.wDay,t.wHour,t.wMinute,t.wSecond);
    va_list a; va_start(a, format); vfprintf(f, format, a); va_end(a);
    fputc('\n', f); fclose(f);
}

static int read_memory(uintptr_t at, void *out, size_t size) {
    SIZE_T got = 0;
    return at > 0x10000 && ReadProcessMemory(GetCurrentProcess(), (void*)at, out, size, &got) && got == size;
}
static int write_memory(uintptr_t at, const void *in, size_t size) {
    SIZE_T got = 0;
    return at > 0x10000 && WriteProcessMemory(GetCurrentProcess(), (void*)at, in, size, &got) && got == size;
}
static uintptr_t pointer_at(uintptr_t at) {
    uintptr_t p = 0;
    return read_memory(at, &p, sizeof(p)) ? p : 0;
}
static int integer_at(uintptr_t at, int *n) { return read_memory(at,n,sizeof(*n)); }

static int paths(void) {
    DWORD n = GetModuleFileNameW(own_module, ini_path, 32768);
    if (!n || n >= 32700) return 0;
    wchar_t *slash = wcsrchr(ini_path,L'\\');
    if (!slash) return 0;
    wcscpy(slash+1,MOD_INI_NAME);
    wcscpy(log_path,ini_path);
    wcscpy(wcsrchr(log_path,L'\\')+1,MOD_LOG_NAME);
    return 1;
}

static int number(const wchar_t *section, const wchar_t *key, double def,
                  double min, double max, double *out) {
    wchar_t text[128], fallback[64], *end;
    swprintf(fallback,64,L"%.8g",def);
    DWORD n = GetPrivateProfileStringW(section,key,fallback,text,128,ini_path);
    errno=0; double value=wcstod(text,&end);
    while (*end==L' ' || *end==L'\t') ++end;
    if (!n || n>=127 || end==text || *end || errno || !isfinite(value) || value<min || value>max) {
        log_line("Invalid setting [%ls] %ls (value=%ls; allowed %.3g to %.3g, decimal point). Mod remains inactive.",section,key,text,min,max); return 0;
    }
    *out=value; return 1;
}
static int boolean(const wchar_t *section,const wchar_t *key,int def,int *out) {
    double d;
    if (!number(section,key,def,0,1,&d) || (d!=0 && d!=1)) {
        log_line("Expected 0 or 1: [%ls] %ls",section,key); return 0;
    }
    *out=(int)d; return 1;
}
#if !defined(TV_VITALS_ONLY)
static int integer_number(const wchar_t *section,const wchar_t *key,int def,int min,int max,int *out) {
    double value;
    if (!number(section,key,def,min,max,&value)) return 0;
    if (value!=floor(value)) { log_line("Expected a whole number: [%ls] %ls",section,key); return 0; }
    *out=(int)value; return 1;
}
#endif
static int load_config(void) {
    int enabled=0;
    if (GetFileAttributesW(ini_path)==INVALID_FILE_ATTRIBUTES) {
        log_line("INI missing; nothing changed."); return 0;
    }
    if (!boolean(L"General",L"Enabled",0,&enabled) || !enabled) {
        log_line("Disabled by General.Enabled."); return 0;
    }
    #if !defined(TV_HUD_ONLY)
    for (int i=0;i<3;++i) {
        ResourceConfig *c=&config[i]; const wchar_t *s=sections[i];
        if (!boolean(s,L"Enabled",0,&c->enabled) ||
            !boolean(s,L"ModifyMaximum",0,&c->modify_maximum) ||
            !boolean(s,L"Infinite",0,&c->infinite) ||
            !boolean(s,L"Regeneration",0,&c->regenerate) ||
            !number(s,L"MaximumMultiplier",1,0.1,100,&c->maximum_multiplier) ||
            !number(s,L"MaximumAdd",0,0,1000000,&c->maximum_add) ||
            !number(s,L"RegenPointsPerSecond",0,0,1000000,&c->points_per_second) ||
            !number(s,L"RegenPercentPerSecond",0,0,100,&c->percent_per_second)) return 0;
    }
    #endif
    #if !defined(TV_VITALS_ONLY)
    int common_fixed=1;
    if (!boolean(L"BarSize",L"Enabled",0,&bar_config.enabled) ||
        !boolean(L"BarSize",L"FitScreen",0,&bar_config.fit_screen) ||
        !boolean(L"BarSize",L"FixedWidth",1,&common_fixed)) return 0;
    for (int i=0;i<3;++i) {
        int fixed_override=-1;
        if (!boolean(L"BarSize",bar_enabled_keys[i],1,&bar_config.resource_enabled[i]) ||
            !integer_number(L"BarSize",bar_fixed_keys[i],-1,-1,1,&fixed_override) ||
            !number(L"BarSize",bar_width_keys[i],1,bar_config.fit_screen?0.01:0.1,bar_config.fit_screen?1:10,&bar_config.width[i]) ||
            !integer_number(L"BarSize",bar_limit_keys[i],0,0,1000000,&bar_config.custom_limit[i])) return 0;
        bar_config.fixed_width[i]=fixed_override<0?common_fixed:fixed_override;
    }
    #endif
    return 1;
}

static int check_version(void) {
    wchar_t exe[32768];
    if (!GetModuleFileNameW(NULL,exe,32768)) return 0;
    wchar_t *name=wcsrchr(exe,L'\\');
    if (!name || _wcsicmp(name+1,L"eldenring.exe")) {
        log_line("Host is not eldenring.exe; nothing changed."); return 0;
    }
    DWORD ignored=0, size=GetFileVersionInfoSizeW(exe,&ignored);
    if (!size) return 0;
    void *buffer=malloc(size); if (!buffer) return 0;
    VS_FIXEDFILEINFO *v=NULL; UINT len=0;
    int ok=GetFileVersionInfoW(exe,0,size,buffer) && VerQueryValueW(buffer,L"\\",(void**)&v,&len) && len>=sizeof(*v);
    if (ok) {
        log_line("Executable version: %u.%u.%u.%u",HIWORD(v->dwFileVersionMS),LOWORD(v->dwFileVersionMS),HIWORD(v->dwFileVersionLS),LOWORD(v->dwFileVersionLS));
        ok=v->dwFileVersionMS==0x00020007 && v->dwFileVersionLS==0x00010000;
    }
    free(buffer);
    if (!ok) log_line("Unsupported executable version. Required: 2.7.1.0. Nothing changed.");
    return ok;
}

/* Require exactly one known instruction pattern AND its expected RIP target. */
static int check_layout(uintptr_t image) {
    IMAGE_DOS_HEADER dos; IMAGE_NT_HEADERS64 nt;
    if (!read_memory(image,&dos,sizeof(dos)) || dos.e_magic!=IMAGE_DOS_SIGNATURE || dos.e_lfanew<=0 || dos.e_lfanew>0x100000) return 0;
    if (!read_memory(image+dos.e_lfanew,&nt,sizeof(nt)) || nt.Signature!=IMAGE_NT_SIGNATURE || nt.FileHeader.Machine!=IMAGE_FILE_MACHINE_AMD64 || nt.OptionalHeader.SizeOfImage<=DEBUG_RVA+0x20) return 0;
    uintptr_t table=image+dos.e_lfanew+24+nt.FileHeader.SizeOfOptionalHeader;
    int found=0; uintptr_t target=0;
    const unsigned char prefix[]={0x48,0x8B,0x05};
    const unsigned char suffix[]={0x48,0x85,0xC0,0x74,0x0F,0x48,0x39,0x88};
    for (WORD i=0;i<nt.FileHeader.NumberOfSections;++i) {
        IMAGE_SECTION_HEADER sec;
        if (!read_memory(table+i*sizeof(sec),&sec,sizeof(sec))) return 0;
        if (memcmp(sec.Name,".text",5)) continue;
        size_t size=sec.Misc.VirtualSize;
        if (size>nt.OptionalHeader.SizeOfImage || sec.VirtualAddress>nt.OptionalHeader.SizeOfImage-size) return 0;
        unsigned char *copy=malloc(size); if (!copy) return 0;
        if (!read_memory(image+sec.VirtualAddress,copy,size)) { free(copy); return 0; }
        for (size_t j=0;j+15<=size;++j) {
            if (!memcmp(copy+j,prefix,3) && !memcmp(copy+j+7,suffix,8)) {
                int32_t rel; memcpy(&rel,copy+j+3,4);
                target=image+sec.VirtualAddress+j+7+rel; ++found;
            }
        }
        free(copy);
    }
    int ok=found==1 && target==image+WORLD_RVA;
    log_line("Layout check: %s (%d signature matches)",ok?"PASS":"FAIL",found);
    return ok;
}

static uintptr_t player_data(uintptr_t image, uintptr_t *player) {
    uintptr_t world=pointer_at(image+WORLD_RVA);
    if (!world) return 0;
    *player=pointer_at(world+PLAYER_OFFSET);
    if (!*player) return 0;
    uintptr_t modules=pointer_at(*player+0x190);
    return modules ? pointer_at(modules) : 0;
}

enum InstructionKind { IK_NONE, IK_LEA_RCX, IK_LEA_R8, IK_LEA_R9, IK_MOV_R9, IK_MOV_EDX };
typedef struct { enum InstructionKind kind; size_t position, length; } Instruction;
typedef const char *(__cdecl *SingletonNameFunction)(const void *reflection);

static int bytes_at(const unsigned char *text,size_t size,size_t at,const unsigned char *value,size_t n) {
    return at<=size && n<=size-at && !memcmp(text+at,value,n);
}
static enum InstructionKind instruction_at(const unsigned char *text,size_t size,size_t at,size_t *length) {
    static const unsigned char lea_rcx[]={0x48,0x8D,0x0D};
    static const unsigned char lea_r8[]={0x4C,0x8D,0x05};
    static const unsigned char lea_r9[]={0x4C,0x8D,0x0D};
    static const unsigned char mov_r9[]={0x4C,0x8B,0xC8};
    if (bytes_at(text,size,at,lea_rcx,3)) { *length=7; return IK_LEA_RCX; }
    if (bytes_at(text,size,at,lea_r8,3)) { *length=7; return IK_LEA_R8; }
    if (bytes_at(text,size,at,lea_r9,3)) { *length=7; return IK_LEA_R9; }
    if (bytes_at(text,size,at,mov_r9,3)) { *length=3; return IK_MOV_R9; }
    return IK_NONE;
}
static int singleton_candidate(const unsigned char *text,size_t size,size_t mov_edx,
                               size_t *first,size_t *derived_name_disp) {
    Instruction in[4]={{IK_MOV_EDX,mov_edx,5}}; int count=1;
    while (count<4) {
        size_t next=in[count-1].position+in[count-1].length, length=0;
        enum InstructionKind kind=instruction_at(text,size,next,&length);
        if (kind!=IK_NONE) in[count++]=(Instruction){kind,next,length};
        else if (next<size && text[next]==0xE8) break;
        else return 0;
    }
    while (count<4) {
        size_t position=in[0].position, length=0; enum InstructionKind kind;
        if (position<7) return 0;
        kind=instruction_at(text,size,position-7,&length);
        if (kind==IK_NONE) {
            kind=instruction_at(text,size,position-3,&length);
            if (kind!=IK_MOV_R9) return 0;
            position-=3;
        } else position-=7;
        memmove(in+1,in,(size_t)count*sizeof(*in)); in[0]=(Instruction){kind,position,length}; ++count;
    }
    int mask=0;
    for (int i=0;i<4;++i) {
        if (in[i].kind==IK_LEA_RCX) mask|=1;
        else if (in[i].kind==IK_LEA_R8) mask|=2;
        else if (in[i].kind==IK_LEA_R9) mask|=4;
        else if (in[i].kind==IK_MOV_R9) mask|=8;
    }
    *first=in[0].position;
    *derived_name_disp=0;
    if (mask==7) {
        for (int i=0;i<4;++i) if (in[i].kind==IK_LEA_R9) {
            *derived_name_disp=in[i].position+3; break;
        }
        if (!*derived_name_disp) return 0;
    }
    return mask;
}
static int conditional_jump_before(const unsigned char *text,size_t size,size_t position,size_t *jump) {
    if (position>=2 && text[position-2]==0x75) { *jump=position-2; return 1; }
    if (position>=6 && text[position-6]==0x0F && text[position-5]==0x85) { *jump=position-6; return 1; }
    (void)size; return 0;
}
static uintptr_t relative_target(uintptr_t section,size_t displacement_position,const unsigned char *text) {
    int32_t displacement; memcpy(&displacement,text+displacement_position,4);
    return section+displacement_position+4+(intptr_t)displacement;
}

static int read_c_string(uintptr_t at,char *out,size_t capacity);

/* Current builds keep the derived singleton name in .rdata. Its initializer
   loads the static instance pointer, tests it, then references that name. */
static uintptr_t derived_static_by_name(uintptr_t image,IMAGE_SECTION_HEADER text_sec,
                                        IMAGE_SECTION_HEADER data_sec,IMAGE_SECTION_HEADER rdata_sec,
                                        const unsigned char *text,size_t text_size,const char *wanted) {
    size_t rdata_size=rdata_sec.Misc.VirtualSize, wanted_size=strlen(wanted)+1;
    if (!rdata_size || wanted_size>rdata_size) return 0;
    unsigned char *rdata=malloc(rdata_size); if (!rdata) return 0;
    if (!read_memory(image+rdata_sec.VirtualAddress,rdata,rdata_size)) { free(rdata); return 0; }
    uintptr_t result=0, text_start=image+text_sec.VirtualAddress;
    uintptr_t data_start=image+data_sec.VirtualAddress, data_end=data_start+data_sec.Misc.VirtualSize;
    static const unsigned char lea_rcx[]={0x48,0x8D,0x0D};
    static const unsigned char mov_rax[]={0x48,0x8B,0x05};
    static const unsigned char test_rax[]={0x48,0x85,0xC0};
    for (size_t name_at=0;name_at+wanted_size<=rdata_size && !result;++name_at) {
        if (memcmp(rdata+name_at,wanted,wanted_size)) continue;
        uintptr_t name_address=image+rdata_sec.VirtualAddress+name_at;
        for (size_t lea=0;lea+7<=text_size && !result;++lea) {
            if (!bytes_at(text,text_size,lea,lea_rcx,3) || relative_target(text_start,lea+3,text)!=name_address) continue;
            size_t earliest=lea>40?lea-40:0;
            for (size_t mov=lea;mov-- > earliest;) {
                if (!bytes_at(text,text_size,mov,mov_rax,3) ||
                    !bytes_at(text,text_size,mov+7,test_rax,3)) continue;
                uintptr_t address=relative_target(text_start,mov+3,text);
                if (address>=data_start && address<data_end) { result=address; break; }
            }
        }
    }
    free(rdata); return result;
}

/* Locate FromSoftware singletons through Dantelion2 reflection. Pattern logic
   follows from-singleton 3.0.1 (MIT OR Apache-2.0), adapted to C. */
static uintptr_t singleton_named(uintptr_t image,const char *wanted) {
    IMAGE_DOS_HEADER dos; IMAGE_NT_HEADERS64 nt; IMAGE_SECTION_HEADER sec, text_sec={0}, data_sec={0}, rdata_sec={0};
    if (!read_memory(image,&dos,sizeof(dos)) || dos.e_magic!=IMAGE_DOS_SIGNATURE) return 0;
    if (!read_memory(image+dos.e_lfanew,&nt,sizeof(nt)) || nt.Signature!=IMAGE_NT_SIGNATURE) return 0;
    uintptr_t table=image+dos.e_lfanew+24+nt.FileHeader.SizeOfOptionalHeader;
    for (WORD i=0;i<nt.FileHeader.NumberOfSections;++i) {
        if (!read_memory(table+i*sizeof(sec),&sec,sizeof(sec))) return 0;
        if (!memcmp(sec.Name,".text",5) && !text_sec.Misc.VirtualSize) text_sec=sec;
        else if (!memcmp(sec.Name,".data",5) && !data_sec.Misc.VirtualSize) data_sec=sec;
        else if (!memcmp(sec.Name,".rdata",6) && !rdata_sec.Misc.VirtualSize) rdata_sec=sec;
    }
    if (!text_sec.Misc.VirtualSize || !data_sec.Misc.VirtualSize || !rdata_sec.Misc.VirtualSize) return 0;
    size_t size=text_sec.Misc.VirtualSize; unsigned char *text=malloc(size); if (!text) return 0;
    if (!read_memory(image+text_sec.VirtualAddress,text,size)) { free(text); return 0; }
    uintptr_t current_static=derived_static_by_name(image,text_sec,data_sec,rdata_sec,text,size,wanted);
    if (current_static) { uintptr_t value=pointer_at(current_static); if (value) { free(text); return value; } }
    uintptr_t static_addresses[512], reflections[512], name_function=0, derived_static=0;
    size_t found=0; int function_mismatch=0;
    uintptr_t text_start=image+text_sec.VirtualAddress, text_end=text_start+size;
    uintptr_t data_start=image+data_sec.VirtualAddress, data_end=data_start+data_sec.Misc.VirtualSize;
    for (size_t start=0;start<size && found<512;++start) {
        size_t first, derived_name_disp; int candidate_kind;
        if (text[start]!=0xBA || !(candidate_kind=singleton_candidate(text,size,start,&first,&derived_name_disp)) ||
            (candidate_kind!=7 && candidate_kind!=11)) continue;
        if (candidate_kind==7) {
            size_t jump; if (!conditional_jump_before(text,size,first,&jump) || jump<3) continue;
            const unsigned char *test=text+jump-3; unsigned char test_rex=test[0], test_modrm=test[2];
            int test_reg1=test_modrm&7, test_reg2=(test_modrm>>3)&7;
            if ((test_rex&0xF8)!=0x48 || (test_modrm&0xC0)!=0xC0 || test_reg1!=test_reg2) continue;
            for (size_t mov_pad=0;mov_pad<=3;++mov_pad) {
                if (jump<3+7+mov_pad) continue;
                size_t mov=jump-3-7-mov_pad; const unsigned char *m=text+mov;
                unsigned char rex=m[0], modrm=m[2];
                if ((rex&0xF8)!=0x48 || (modrm&0xC0)!=0 || (modrm&7)!=5 ||
                    (((rex>>2)&1)!=(test_rex&1)) || ((modrm>>3)&7)!=test_reg1) continue;
                uintptr_t address=relative_target(text_start,mov+3,text);
                uintptr_t name_address=relative_target(text_start,derived_name_disp,text);
                if (address<data_start || address>=data_end) break;
                char name[128];
                if (read_c_string(name_address,name,sizeof(name)) && !strcmp(name,wanted)) derived_static=address;
                break;
            }
            continue;
        }
        for (size_t call_pad=0;call_pad<=1;++call_pad) {
            if (first<5+call_pad) continue;
            size_t call=first-5-call_pad; if (text[call]!=0xE8 || call<7) continue;
            size_t lea=call-7; static const unsigned char lea_rcx[]={0x48,0x8D,0x0D};
            if (!bytes_at(text,size,lea,lea_rcx,3)) continue;
            size_t jump; if (!conditional_jump_before(text,size,lea,&jump) || jump<3) continue;
            const unsigned char *test=text+jump-3; unsigned char test_rex=test[0], test_modrm=test[2];
            int test_reg1=test_modrm&7, test_reg2=(test_modrm>>3)&7;
            if ((test_rex&0xF8)!=0x48 || (test_modrm&0xC0)!=0xC0 || test_reg1!=test_reg2) continue;
            for (size_t mov_pad=0;mov_pad<=3;++mov_pad) {
                if (jump<3+7+mov_pad) continue;
                size_t mov=jump-3-7-mov_pad; const unsigned char *m=text+mov;
                unsigned char rex=m[0], modrm=m[2];
                if ((rex&0xF8)!=0x48 || (modrm&0xC0)!=0 || (modrm&7)!=5 ||
                    (((rex>>2)&1)!=(test_rex&1)) || ((modrm>>3)&7)!=test_reg1) continue;
                uintptr_t address=relative_target(text_start,mov+3,text);
                uintptr_t reflection=relative_target(text_start,lea+3,text);
                uintptr_t function=relative_target(text_start,call+1,text);
                if (address<data_start || address>=data_end || function<text_start || function>=text_end) break;
                int duplicate=0; for (size_t i=0;i<found;++i) if (static_addresses[i]==address) duplicate=1;
                if (!duplicate) { static_addresses[found]=address; reflections[found]=reflection; ++found; }
                if (!name_function) name_function=function; else if (name_function!=function) function_mismatch=1;
                break;
            }
            break;
        }
    }
    free(text);
    if (derived_static) { uintptr_t value=pointer_at(derived_static); if (value) return value; }
    if (!found || !name_function || function_mismatch) return 0;
    int initialized=0; for (size_t i=0;i<found;++i) if (pointer_at(static_addresses[i])) { initialized=1; break; }
    if (!initialized) return 0;
    SingletonNameFunction get_name=(SingletonNameFunction)name_function;
    for (size_t i=0;i<found;++i) {
        const char *name=get_name((const void*)reflections[i]);
        if (name && !strcmp(name,wanted)) { uintptr_t value=pointer_at(static_addresses[i]); if (value) return value; }
    }
    return 0;
}

static int read_c_string(uintptr_t at,char *out,size_t capacity) {
    if (!capacity) return 0;
    for (size_t i=0;i<capacity;++i) {
        if (!read_memory(at+i,out+i,1)) return 0;
        if (!out[i]) return 1;
    }
    out[capacity-1]=0; return 0;
}

static void format_qword_dump(uintptr_t base,size_t offset,size_t count,char *out,size_t capacity) {
    size_t used=0;
    if (!capacity) return;
    out[0]=0;
    for (size_t i=0;i<count && used+32<capacity;++i) {
        uint64_t value=0;
        int ok=read_memory(base+offset+i*8,&value,sizeof(value));
        int n=ok?snprintf(out+used,capacity-used,"%s+%zX:%016llX",i?" ":"",offset+i*8,(unsigned long long)value):snprintf(out+used,capacity-used,"%s+%zX:????????????????",i?" ":"",offset+i*8);
        if (n<0 || (size_t)n>=capacity-used) break;
        used+=(size_t)n;
    }
}

enum MenuLookupStage {
    MENU_LOOKUP_NOT_STARTED=0,
    MENU_LOOKUP_SINGLETON_MISSING=1,
    MENU_LOOKUP_REPOSITORY_FOUND=2,
    MENU_LOOKUP_HOLDER_INVALID=3,
    MENU_LOOKUP_PARAM_FILE_FOUND=4,
    MENU_LOOKUP_MENU_PARAM_FOUND=5,
    MENU_LOOKUP_READY=6
};
static int menu_lookup_stage=MENU_LOOKUP_NOT_STARTED;
static int menu_lookup_bucket=-1;
static int menu_lookup_holder_offset=0;
static uint32_t menu_lookup_bucket_count=0;
static int menu_lookup_route=0;
static uintptr_t fd4_repository_diagnostic=0, fd4_buckets_diagnostic=0;
static uint32_t fd4_bucket_count_diagnostic=0, fd4_bucket_scan_limit=0, fd4_entries_visited=0, fd4_files_seen=0;
static uintptr_t fd4_first_head=0, fd4_first_entry=0, fd4_candidate_entry=0, fd4_candidate_file=0;
static uint64_t fd4_candidate_size=0;
static uint32_t solo_holder143_count=0;
static uintptr_t solo_holder143_first=0, solo_param_cap_diagnostic=0, solo_param_file_diagnostic=0;
static uint64_t solo_param_file_size=0;
static uintptr_t solo_repository_diagnostic=0;
static uint32_t solo_holder_base=0, solo_holder_stride=0;
static int solo_rtti_valid=0;
static uintptr_t solo_rtti_vtable=0, solo_rtti_first_candidate=0, solo_slot_value=0, solo_slot_vtable=0;
static char menu_lookup_last_param_name[64]="";
static uint16_t menu_lookup_last_row_count=0;
static unsigned char menu_lookup_last_format=0;

static uintptr_t menu_row_from_file(uintptr_t file,uint64_t file_size) {
    unsigned char header[0x30];
    if (!read_memory(file,header,sizeof(header))) return 0;
    uint16_t rows; memcpy(&rows,header+0x0A,2);
    menu_lookup_last_row_count=rows;
    unsigned char format=header[0x2D]; menu_lookup_last_format=format;
    char name[64]={0}; uintptr_t name_at=file+0x0C;
    if (format&0x80) {
        uint32_t offset; memcpy(&offset,header+0x10,4);
        if (!offset || offset>=file_size) return 0;
        name_at=file+offset;
    }
    if (!read_c_string(name_at,name,sizeof(name))) { strcpy(menu_lookup_last_param_name,"<unreadable>"); return 0; }
    strcpy(menu_lookup_last_param_name,name);
    if (!rows || strcmp(name,"MENU_COMMON_PARAM_ST")) return 0;
    menu_lookup_stage=MENU_LOOKUP_MENU_PARAM_FOUND;
    size_t descriptor=0x30+(((format&4)||((format&1)&&(format&2)))?0x10:0);
    uint32_t row_id=1; if (!read_memory(file+descriptor,&row_id,4) || row_id!=0) return 0;
    uint64_t data_offset=0;
    if (format&4) { if (!read_memory(file+descriptor+8,&data_offset,8)) return 0; }
    else { uint32_t short_offset; if (!read_memory(file+descriptor+4,&short_offset,4)) return 0; data_offset=short_offset; }
    if (data_offset+0x14>file_size) return 0;
    uintptr_t row=file+(uintptr_t)data_offset; int limits[3];
    if (!read_memory(row+8,limits,sizeof(limits))) return 0;
    for (int i=0;i<3;++i) if (limits[i]<1 || limits[i]>1000000) return 0;
    menu_lookup_stage=MENU_LOOKUP_READY;
    return row;
}

static uintptr_t menu_common_row_general(uintptr_t repository) {
    /* FD4ParamRepository embeds FD4ResCapHolder at +0x78. Its bucket count
       and buckets pointer are at +0x94/+0x98. Each entry is FD4ParamResCap:
       next_item at +0x50, file size at +0x78 and file data at +0x80. */
    uint32_t bucket_count=0;
    if (!read_memory(repository+0x94,&bucket_count,sizeof(bucket_count)) || bucket_count>65536) return 0;
    uintptr_t buckets=pointer_at(repository+0x98);
    if (!buckets || (buckets&7)) return 0;
    fd4_bucket_count_diagnostic=bucket_count;
    fd4_buckets_diagnostic=buckets;
    fd4_first_head=fd4_first_entry=fd4_candidate_entry=fd4_candidate_file=0;
    fd4_candidate_size=0;
    /* A zero count is not a table. Scanning it produced false positives in
       2.7.1.0 because the pointer was actually a class-name string. */
    if (!bucket_count) return 0;
    uint32_t scan_limit=bucket_count;
    fd4_bucket_scan_limit=scan_limit;
    menu_lookup_holder_offset=0x94;
    menu_lookup_bucket_count=bucket_count;
    size_t visited=0;
    uintptr_t heads[128];
    for (uint32_t block=0;block<scan_limit && visited<65536;block+=128) {
        uint32_t block_count=scan_limit-block; if (block_count>128) block_count=128;
        uintptr_t *block_at=(uintptr_t*)(buckets+(uintptr_t)block*sizeof(uintptr_t));
        if (!read_memory((uintptr_t)block_at,heads,(size_t)block_count*sizeof(uintptr_t))) {
            for (uint32_t i=0;i<block_count;++i) heads[i]=pointer_at((uintptr_t)block_at+(uintptr_t)i*sizeof(uintptr_t));
        }
        for (uint32_t item=0;item<block_count && visited<65536;++item) {
        uint32_t bucket_index=block+item;
        uintptr_t current=heads[item];
        if (current && !fd4_first_head) fd4_first_head=current;
        size_t chain=0;
        while (current && chain++<1024 && visited++<65536) {
            ++fd4_entries_visited;
            if (!fd4_first_entry) fd4_first_entry=current;
            uint64_t file_size=0;
            if (read_memory(current+0x78,&file_size,sizeof(file_size)) && file_size>=0x60 && file_size<=0x1000000) {
                uintptr_t file=pointer_at(current+0x80);
                if (file) {
                    ++fd4_files_seen;
                    if (!fd4_candidate_entry) {
                        fd4_candidate_entry=current; fd4_candidate_file=file; fd4_candidate_size=file_size;
                    }
                    menu_lookup_stage=MENU_LOOKUP_PARAM_FILE_FOUND;
                    uintptr_t row=menu_row_from_file(file,file_size);
                    if (row) { menu_lookup_bucket=(int)bucket_index; return row; }
                }
            }
            uintptr_t next=pointer_at(current+0x50);
            if (next==current) break;
            current=next;
        }
        }
    }
    return 0;
}

static uintptr_t menu_common_row_solo(uintptr_t repository) {
    /* The 2.7.1.0 constructor allocates 0x37C8 bytes and accesses a member
       at +0x3710, matching 194 holders of 0x48 bytes from +0x80. Try the
       known index first, then verify every other holder by the param name. */
    solo_holder143_count=0; solo_holder143_first=0;
    solo_param_cap_diagnostic=solo_param_file_diagnostic=0; solo_param_file_size=0;
    solo_holder_base=0x80; solo_holder_stride=0x48;
    for (uint32_t order=0;order<194;++order) {
        uint32_t holder_index=order?order-1:143;
        if (order && holder_index>=143) ++holder_index;
        uintptr_t holder=repository+solo_holder_base+(uintptr_t)holder_index*solo_holder_stride;
        uint32_t count=0;
        if (!read_memory(holder,&count,sizeof(count))) continue;
        if (holder_index==143) solo_holder143_count=count;
        if (count<1 || count>8) continue;
        for (uint32_t cap_index=0;cap_index<count;++cap_index) {
            uintptr_t wrapper=pointer_at(holder+8u+(uintptr_t)cap_index*8u);
            if (!wrapper) continue;
            if (holder_index==143 && !solo_holder143_first) solo_holder143_first=wrapper;
            uintptr_t param_cap=pointer_at(wrapper+0x80);
            if (!param_cap) continue;
            uint64_t file_size=0;
            if (!read_memory(param_cap+0x78,&file_size,sizeof(file_size)) || file_size<0x60 || file_size>0x1000000) continue;
            uintptr_t file=pointer_at(param_cap+0x80);
            if (!file) continue;
            solo_param_cap_diagnostic=param_cap; solo_param_file_diagnostic=file; solo_param_file_size=file_size;
            menu_lookup_stage=MENU_LOOKUP_PARAM_FILE_FOUND;
            uintptr_t row=menu_row_from_file(file,file_size);
            if (row) { menu_lookup_bucket=(int)holder_index; return row; }
        }
    }
    return 0;
}

static uintptr_t solo_imp_vtable(uintptr_t image) {
    uint32_t col[6];
    IMAGE_DOS_HEADER dos; IMAGE_NT_HEADERS64 nt;
    if (!read_memory(image,&dos,sizeof(dos)) || dos.e_magic!=IMAGE_DOS_SIGNATURE ||
        !read_memory(image+dos.e_lfanew,&nt,sizeof(nt)) || nt.Signature!=IMAGE_NT_SIGNATURE) return 0;
    uintptr_t col_pointer=pointer_at(image+SOLO_IMP_VTABLE_RVA-8);
    if ((col_pointer!=image+SOLO_IMP_COL_RVA &&
         col_pointer!=nt.OptionalHeader.ImageBase+SOLO_IMP_COL_RVA) ||
        !read_memory(image+SOLO_IMP_COL_RVA,col,sizeof(col)) ||
        col[0]!=1 || col[1]!=0 || col[2]!=0 ||
        col[3]!=SOLO_IMP_TYPE_RVA || col[5]!=SOLO_IMP_COL_RVA) return 0;
    char name[80];
    if (!read_c_string(image+SOLO_IMP_TYPE_RVA+0x10,name,sizeof(name)) ||
        strcmp(name,".?AVSoloParamRepositoryImp@CS@@")) return 0;
    uintptr_t first=pointer_at(image+SOLO_IMP_VTABLE_RVA);
    if (!first || ((first<image || first>=image+nt.OptionalHeader.SizeOfImage) &&
                   (first<nt.OptionalHeader.ImageBase ||
                    first>=nt.OptionalHeader.ImageBase+nt.OptionalHeader.SizeOfImage))) return 0;
    return image+SOLO_IMP_VTABLE_RVA;
}

static uintptr_t menu_common_row_rtti(uintptr_t image) {
    uintptr_t vtable=solo_imp_vtable(image);
    solo_rtti_vtable=vtable;
    if (!vtable) return 0;
    unsigned char store[7];
    if (!read_memory(image+SOLO_SLOT_STORE_RVA,store,sizeof(store)) ||
        memcmp(store,"\x48\x89\x05",3)) return 0;
    int32_t displacement; memcpy(&displacement,store+3,sizeof(displacement));
    if (SOLO_SLOT_STORE_RVA+7+(int64_t)displacement!=SOLO_INSTANCE_SLOT_RVA) return 0;
    solo_rtti_valid=1;
    menu_lookup_route=3;
    solo_slot_value=pointer_at(image+SOLO_INSTANCE_SLOT_RVA);
    if (!solo_slot_value) { menu_lookup_stage=MENU_LOOKUP_HOLDER_INVALID; return 0; }
    solo_slot_vtable=pointer_at(solo_slot_value);
    if (solo_slot_vtable!=vtable) { menu_lookup_stage=MENU_LOOKUP_HOLDER_INVALID; return 0; }
    solo_rtti_first_candidate=solo_slot_value;
    solo_repository_diagnostic=solo_slot_value;
    menu_lookup_stage=MENU_LOOKUP_REPOSITORY_FOUND;
    uintptr_t row=menu_common_row_solo(solo_slot_value);
    if (!row && menu_lookup_stage<MENU_LOOKUP_PARAM_FILE_FOUND) menu_lookup_stage=MENU_LOOKUP_HOLDER_INVALID;
    return row;
}

static int singleton_is_type_descriptor(uintptr_t instance,const char *name) {
    char actual[80];
    uintptr_t name_pointer=pointer_at(instance+0x38);
    return name_pointer && read_c_string(name_pointer,actual,sizeof(actual)) && !strcmp(actual,name);
}

static uintptr_t menu_common_row(uintptr_t image) {
    menu_lookup_stage=MENU_LOOKUP_SINGLETON_MISSING; menu_lookup_bucket=-1;
    menu_lookup_holder_offset=0; menu_lookup_bucket_count=0; menu_lookup_route=0;
    fd4_repository_diagnostic=fd4_buckets_diagnostic=0;
    fd4_bucket_count_diagnostic=fd4_bucket_scan_limit=fd4_entries_visited=fd4_files_seen=0;
    fd4_first_head=fd4_first_entry=fd4_candidate_entry=fd4_candidate_file=0; fd4_candidate_size=0;
    solo_repository_diagnostic=0;
    solo_holder143_count=0; solo_holder143_first=0;
    solo_param_cap_diagnostic=solo_param_file_diagnostic=0; solo_param_file_size=0;
    solo_holder_base=0x80; solo_holder_stride=0x48;
    solo_rtti_valid=0; solo_rtti_vtable=solo_rtti_first_candidate=solo_slot_value=solo_slot_vtable=0;
    menu_lookup_last_param_name[0]=0; menu_lookup_last_row_count=0; menu_lookup_last_format=0;
    uintptr_t rtti_row=menu_common_row_rtti(image);
    if (rtti_row) return rtti_row;
    if (solo_rtti_valid) return 0;
    uintptr_t fd4=singleton_named(image,"FD4ParamRepository");
    if (fd4 && !singleton_is_type_descriptor(fd4,"FD4ParamRepository")) {
        fd4_repository_diagnostic=fd4;
        menu_lookup_stage=MENU_LOOKUP_REPOSITORY_FOUND;
        menu_lookup_route=1;
        uintptr_t general_row=menu_common_row_general(fd4);
        if (general_row) return general_row;
    }
    /* Try the documented indexed route if the general repository did not
       yield a validated row. Clear any candidate-name diagnostics first. */
    menu_lookup_last_param_name[0]=0; menu_lookup_last_row_count=0; menu_lookup_last_format=0;
    if (fd4) menu_lookup_stage=MENU_LOOKUP_REPOSITORY_FOUND;
    uintptr_t repository=singleton_named(image,"SoloParamRepository");
    if (!repository || singleton_is_type_descriptor(repository,"SoloParamRepository")) {
        menu_lookup_stage=MENU_LOOKUP_HOLDER_INVALID;
        return 0;
    }
    menu_lookup_stage=MENU_LOOKUP_REPOSITORY_FOUND; menu_lookup_route=2;
    solo_repository_diagnostic=repository;
    uintptr_t solo_row=menu_common_row_solo(repository);
    menu_lookup_holder_offset=(int)solo_holder_base; menu_lookup_bucket_count=solo_holder_stride;
    if (solo_row) { menu_lookup_holder_offset=(int)solo_holder_base; menu_lookup_bucket_count=solo_holder_stride; return solo_row; }
    if (menu_lookup_stage<MENU_LOOKUP_PARAM_FILE_FOUND) menu_lookup_stage=MENU_LOOKUP_HOLDER_INVALID;
    return 0;
}

static void update_bar_sizes(uintptr_t row,const int maximum[3],uintptr_t player_data,BarState *state) {
    if (!row) return;
    if (!state->initialized || state->row!=row) {
        int original[3]; if (!read_memory(row+8,original,sizeof(original))) return;
        for (int i=0;i<3;++i) if (original[i]<1 || original[i]>1000000) return;
        state->row=row; state->player_data=0; state->initialized=1;
        memcpy(state->vanilla,original,sizeof(original));
        log_line("HUD limits acquired: HP=%d FP=%d Stamina=%d",original[0],original[1],original[2]);
    }
    if (state->player_data!=player_data) {
        state->player_data=player_data;
        memcpy(state->baseline_maximum,maximum,sizeof(state->baseline_maximum));
        log_line("HUD baseline maxima: HP=%d FP=%d Stamina=%d",maximum[0],maximum[1],maximum[2]);
    }
    for (int i=0;i<3;++i) {
        if (!bar_config.resource_enabled[i]) continue;
        int vanilla=bar_config.custom_limit[i]>0?bar_config.custom_limit[i]:state->vanilla[i];
        int target=bar_config.fit_screen
            ? fit_screen_bar_limit(maximum[i],bar_config.width[i])
            : visual_bar_limit(maximum[i],vanilla,state->baseline_maximum[i],bar_config.width[i],bar_config.fixed_width[i]);
        int current; uintptr_t address=row+8+(uintptr_t)i*4;
        if (integer_at(address,&current) && current!=target) write_memory(address,&target,sizeof(target));
    }
}

static void enable_byte(uintptr_t address) {
    unsigned char v=0;
    if (read_memory(address,&v,1) && v==0) { v=1; write_memory(address,&v,1); }
}

static DWORD WINAPI worker(void *unused) {
    (void)unused;
    /* Pin before doing work: unloading a DLL with a live worker is unsupported. */
    HMODULE pinned;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,
                            (LPCWSTR)(uintptr_t)&worker,&pinned)) return 0;
    if (!paths()) return 0;
    log_line(MOD_BANNER);
    if (!check_version() || !load_config()) return 0;
    if (bar_config.enabled && bar_config.fit_screen)
        log_line("Fit-screen bar sizing enabled: limits follow resource maxima; widths are fractions of the HUD artwork.");
    if (GetModuleHandleW(L"EasyAntiCheat_EOS.dll") || GetModuleHandleW(L"EasyAntiCheat_x64.dll")) {
        log_line("Anti-cheat module detected; nothing changed."); return 0;
    }
    uintptr_t image=(uintptr_t)GetModuleHandleW(NULL);
    /* Native loaders may inject DLLs before the world is ready. Use a bounded retry. */
    int ready=0;
    for (int tries=0;tries<6 && !ready;++tries) { Sleep(1000); ready=check_layout(image); }
    if (!ready) { log_line("Layout unavailable. Nothing changed."); return 0; }
    log_line("Ready; waiting for a living local player. Offline ME3 profile required.");
    uintptr_t previous_data=0, previous_player=0;
    MaximumState maxima[3]={{0}};
    BarState bars={0}; uintptr_t menu_row=0; int menu_attempts=0, menu_retry_ticks=0;
    double fractions[3]={0};
    LARGE_INTEGER frequency,last,now;
    QueryPerformanceFrequency(&frequency); QueryPerformanceCounter(&last);
    for (;;) {
        Sleep(16); QueryPerformanceCounter(&now);
        double dt=(double)(now.QuadPart-last.QuadPart)/frequency.QuadPart; last=now;
        uintptr_t player=0, data=player_data(image,&player);
        if (!data) { memset(fractions,0,sizeof(fractions)); continue; }
        if (data!=previous_data || player!=previous_player) {
            memset(maxima,0,sizeof(maxima)); memset(fractions,0,sizeof(fractions));
            previous_data=data; previous_player=player;
            log_line("Local player acquired.");
        }
        int hp;
        if (!integer_at(data+0x138,&hp) || hp<=0) { memset(fractions,0,sizeof(fractions)); continue; }
        int current[3], maximum[3], base[3], valid=1;
        for (int i=0;i<3;++i) {
            if (!integer_at(data+current_offsets[i],&current[i]) || !integer_at(data+maximum_offsets[i],&maximum[i]) || !integer_at(data+base_offsets[i],&base[i]) || current[i]<0 || maximum[i]<1 || maximum[i]>1000000 || base[i]<1 || base[i]>1000000 || current[i]>1000000) valid=0;
        }
        if (!valid) { memset(fractions,0,sizeof(fractions)); continue; }
        uintptr_t verified_player=0;
        if (player_data(image,&verified_player)!=data || verified_player!=player) continue;
        if (bar_config.enabled) {
            if (menu_retry_ticks>0) --menu_retry_ticks;
            if (!menu_row && menu_attempts<6 && menu_retry_ticks==0) {
                menu_row=menu_common_row(image); ++menu_attempts; menu_retry_ticks=60;
                if (menu_row) log_line("Visual bar sizing enabled (repository route %d, index %d).",menu_lookup_route,menu_lookup_bucket);
                else if (menu_attempts==6) {
                    char candidate_head[384]="";
                    if (solo_rtti_first_candidate) format_qword_dump(solo_rtti_first_candidate,0,12,candidate_head,sizeof(candidate_head));
                    log_line("Could not acquire MenuCommonParam (lookup stage %d, route=%d, rttiValid=%d, vtable=%p, instanceSlot=%p, instanceVtable=%p, candidateHead=%s, holder143_count=%u, wrapper=%p, paramCap=%p, file=%p, fileSize=%llu, name=%s, rows=%u, format=0x%02X); resource features remain active.",menu_lookup_stage,menu_lookup_route,solo_rtti_valid,(void*)solo_rtti_vtable,(void*)solo_slot_value,(void*)solo_slot_vtable,candidate_head,solo_holder143_count,(void*)solo_holder143_first,(void*)solo_param_cap_diagnostic,(void*)solo_param_file_diagnostic,(unsigned long long)solo_param_file_size,menu_lookup_last_param_name,menu_lookup_last_row_count,menu_lookup_last_format);
                }
            }
            update_bar_sizes(menu_row,maximum,data,&bars);
        }
        for (int i=0;i<3;++i) {
            ResourceConfig *c=&config[i]; if (!c->enabled) continue;
            if (c->modify_maximum) {
                int adjusted=track_maximum(base[i],c,&maxima[i]);
                if (adjusted!=base[i]) write_memory(data+base_offsets[i],&adjusted,sizeof(adjusted));
            }
            int next=current[i];
            if (c->infinite) {
                if (i==0) {
                    /* Per-player no-damage/no-death bits, never global enemy flags. */
                    unsigned char flags=0;
                    if (read_memory(data+0x19B,&flags,1)) { flags|=3; write_memory(data+0x19B,&flags,1); }
                } else if (i==1) {
                    enable_byte(image+DEBUG_RVA+5);
                    enable_byte(image+DEBUG_RVA+0x11); /* Ashes of War FP */
                } else enable_byte(image+DEBUG_RVA+4);
                next=maximum[i]; fractions[i]=0;
            } else next=regenerated_value(current[i],maximum[i],hp>0,c,dt,&fractions[i]);
            /* Re-read to avoid overwriting damage/healing that occurred during this tick. */
            if (next!=current[i]) {
                int latest;
                if (integer_at(data+current_offsets[i],&latest) && latest==current[i] && (i!=0 || latest>0))
                    write_memory(data+current_offsets[i],&next,sizeof(next));
            }
        }
    }
}

BOOL WINAPI DllMain(HINSTANCE module,DWORD reason,LPVOID reserved) {
    (void)reserved;
    if (reason==DLL_PROCESS_ATTACH) {
        own_module=module;
        DisableThreadLibraryCalls(module);
        HANDLE thread=CreateThread(NULL,0,worker,NULL,0,NULL);
        if (thread) CloseHandle(thread);
    }
    return TRUE;
}
