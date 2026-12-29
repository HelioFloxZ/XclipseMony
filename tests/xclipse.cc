// Tests Samsung Exynos Xclipse DRM render node detection (drivers/xclipse.h).
//   clang++ -std=c++20 -Idrivers tests/xclipse.cc -o /tmp/xclipse && /tmp/xclipse
#include "xclipse.h"
#include <stdio.h>
int main(){
  char path[64]={};
  int fd=xc_open(path,sizeof path);
  if(fd<0){ printf("no Xclipse (amdgpu) render node found\n"); return 0; }
  bool amd=xc_is_amdgpu(fd);
  close(fd);
  bool present=xc_present();
  printf("xc_open=%s amdgpu=%d xc_present=%d\n",path,amd,present);
  return amd&&present?0:1;
}
