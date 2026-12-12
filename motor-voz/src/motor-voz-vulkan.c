#include <windows.h>
#include <stdio.h>
#include <fcntl.h>
#include <io.h>
#include "whisper.h"
#define SYM(fn) __typeof__(&fn) api_##fn=(void*)GetProcAddress(lib,#fn); if(!api_##fn)return 3;
static short pcm[96000];
static float samples[96000];
static char text[16384];
int main(int argc,char**argv){
 if(argc!=2)return 1;
 _setmode(_fileno(stdin),_O_BINARY);_setmode(_fileno(stdout),_O_BINARY);
 HMODULE lib=LoadLibraryA("whisper.dll");if(!lib)return 2;
 SYM(whisper_context_default_params)
 SYM(whisper_init_from_file_with_params)
 SYM(whisper_full_default_params)
 SYM(whisper_full)
 SYM(whisper_full_n_segments)
 SYM(whisper_full_get_segment_text)
 SYM(whisper_free)
 struct whisper_context_params c=api_whisper_context_default_params();
 c.use_gpu=true;c.flash_attn=true;
 struct whisper_context *ctx=api_whisper_init_from_file_with_params(argv[1],c);
 if(!ctx)return 4;
 fwrite("\0CTS",1,4,stdout);fflush(stdout);
 unsigned int n;
 while(fread(&n,4,1,stdin)==1){
  n=__builtin_bswap32(n);int lang=getchar();
  if(n>192000||!n||n%2||fread(pcm,1,n,stdin)!=n)break;
  int len=n/2<17600?17600:n/2;
  for(int i=0;i<len;i++)samples[i]=i<n/2?pcm[i]/32768.f:0;
  struct whisper_full_params p=api_whisper_full_default_params(WHISPER_SAMPLING_GREEDY);
  p.language=lang==1?"pt":lang==2?"en":"auto";
  p.audio_ctx=384;p.greedy.best_of=1;p.no_context=true;p.print_progress=false;p.print_timestamps=false;p.temperature_inc=0;p.n_threads=4;
  text[0]=0;
  if(!api_whisper_full(ctx,p,samples,len)){
    for(int i=0;i<api_whisper_full_n_segments(ctx);i++)
      strncat(text,api_whisper_full_get_segment_text(ctx,i),sizeof(text)-strlen(text)-1);
  }
  size_t size=strlen(text);putchar(size>>8);putchar(size&255);fwrite(text,1,size,stdout);fflush(stdout);
 }
 api_whisper_free(ctx);
}


