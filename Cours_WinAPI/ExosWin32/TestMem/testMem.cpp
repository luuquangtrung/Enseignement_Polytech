#include <malloc.h>
#include <memory.h> // ou <string.h>
#include <stdio.h>

int main()
{
  static const size_t alignment = 1ULL<<8;
  int stepGB=1, szGB=0;
  bool first=true;
  while(true)
  {
    szGB+=stepGB;
    size_t sz=szGB*(1ULL<<30);
    void* ptr=_aligned_malloc(sz, alignment);
    if(ptr)
    {
      memset(ptr, 0x80, sz);
      printf("malloc %3dGB : %016IX : @%p\n", szGB, sz, ptr);
      _aligned_free(ptr);
      if(stepGB>0) { if(first) stepGB<<=1; }
      else stepGB=-(stepGB>>1);
    }
    else
    {
      first=false;
      printf("malloc %3dGB : %016IX : ERROR\n", szGB, sz);
      if(stepGB>0) stepGB=-(stepGB>>1);
      else;
    }
    if(!stepGB) break;
  }
  return true;
}
