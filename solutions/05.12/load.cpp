#include <dlfcn.h>
#include <cstdint>
#include <cstdio>
int main(int argc,char**argv){
 if(argc!=2)return 1;
 auto* h=dlopen(argv[1],RTLD_NOW|RTLD_LOCAL);
 if(!h){puts(dlerror());return 2;}
 auto f=reinterpret_cast<uint64_t(*)(uint64_t)>(dlsym(h,"elf_step"));
 if(!f||f(5)!=12)return 3;
 printf("elf_step(5)=%llu\n",static_cast<unsigned long long>(f(5)));
 return dlclose(h);
}
