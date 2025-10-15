// student id: 2024200000
// please change the above line to your student id

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <iostream>
#include <unistd.h>
#include<getopt.h>
#include<cstdint>//使用uint64_t需要
using namespace std;
struct Cacheline{
  bool valid;//看这行是否储存了数据
  uint64_t tag;
  int counter;//实现简单计时
};


void printSummary(int hits, int misses, int evictions)
{
  printf("hits:%d misses:%d evictions:%d\n", hits, misses, evictions);
  FILE *output_fp = fopen(".csim_results", "w");
  assert(output_fp);
  fprintf(output_fp, "%d %d %d\n", hits, misses, evictions);
  fclose(output_fp);
}

void printHelp(const char *name)
{
  printf(
      "Usage: %s [-hv] -s <num> -E <num> -b <num> -t <file>\n"
      "Options:\n"
      "  -h         Print this help message.\n"
      "  -v         Optional verbose flag.\n"
      "  -s <num>   Number of set index bits.\n"
      "  -E <num>   Number of lines per set.\n"
      "  -b <num>   Number of block offset bits.\n"
      "  -t <file>  Trace file.\n\n"
      "Examples:\n"
      "  linux>  %s -s 4 -E 1 -b 4 -t traces/yi.trace\n"
      "  linux>  %s -v -s 8 -E 2 -b 4 -t traces/yi.trace\n",
      name, name, name);
}
void accessCache(uint64_t dizhi,int s,int E,int b,Cacheline** cache,int &hits,int &misses,int &evictions,int &timer,bool verbose)
{
  uint64_t s_index=(dizhi>>b)&((1ULL<<s)-1);//按位与的右边创建一个“掩码”，用它来屏蔽掉除了最低 s 位之外的所有高位
  uint64_t tag_index=(dizhi>>(s+b));
  Cacheline* current=cache[s_index];
  for (int i=0;i<E;i++){
    if(current[i].valid && current[i].tag==tag_index){
      hits++;
      if(verbose)
      printf("hit");
      current[i].counter=timer;
      timer++;
      return;
    }
  }
  misses++;//没有返回，说明未命中
  if(verbose)
  printf("miss");
  for (int i=0;i<E;i++){
    if(!current[i].valid){
      current[i].valid=true;
      current[i].tag=tag_index;
      current[i].counter=timer;
      timer++;
      return;
    }
  }
  evictions++;//得替换了
  if(verbose)printf("eviction");
  int victim_index=0;
  int mini_counter=current[0].counter;
  for (int i=1;i<E;i++){
    if(current[i].counter<mini_counter){
      mini_counter=current[i].counter;
      victim_index=i;
    }
  }
  current[victim_index].tag=tag_index;
  current[victim_index].counter=timer;
  timer++;
  
}
int main(int argc, char *argv[])
{
  
  //读取命令行参数并储存
  int s = 0, E = 0, b = 0;//s组多少个，E行数，b块偏移位数
  char *trace_file=nullptr;//指向文件名字符串
  bool verbose=false;
  int opt;
  while((opt=getopt(argc,argv,"hvs:E:b:t:"))!=-1){
    switch(opt){
      case 's':
        s=atoi(optarg);
        break;
      case 'E':
        E=atoi(optarg);
        break;
      case 'b':
        b=atoi(optarg);
        break;
      case 't':
        trace_file=optarg;
        break;
      case 'v':
        verbose=true;
        break;
      case 'h':
      default:
        printHelp(argv[0]);
        exit(0);
    }
  }

    if (s == 0 || E == 0 || b == 0 || trace_file == nullptr) {
        printf("Error: Missing required command-line arguments.\n");
        printHelp(argv[0]);
        exit(1);
    }
  int hits=0,misses=0,evictions=0;
  int timer=0;//计时
  long long S=1<<s;
  //内存分配
  Cacheline** cache=new Cacheline*[S];
  for(int i=0;i<S;i++){
    cache[i]=new Cacheline[E];
    for (int j=0;j<E;j++){
      cache[i][j].valid=false;
      cache[i][j].counter=0;
    }
  }
  FILE* fp=fopen(trace_file,"r");
  if(!fp)
  {printf("无法打开文件");
    exit(1);
  }
  char operation;
  uint64_t dizhi;
  int size;

    
  char line[256];
while (fgets(line, sizeof(line), fp)) {
    if (sscanf(line, " %c %lx,%d", &operation, &dizhi, &size) == 3) {
        if(verbose==true){
      printf("%c %lx,%d",operation,dizhi,size);
    
    }
    if(operation=='L'||operation=='S')
    //读和写
    {
      accessCache(dizhi,s,E,b,cache,hits,misses,evictions,timer,verbose);
    } 
    else if(operation=='M'){
      accessCache(dizhi,s,E,b,cache,hits,misses,evictions,timer,verbose);
      accessCache(dizhi,s,E,b,cache,hits,misses,evictions,timer,verbose);
    }
  }
}//%c之前加个空格，避免读入换行符等等
  
  // printHelp(argv[0]);

  fclose(fp);
  printSummary(hits,misses,evictions);
  for (int i=0;i<S;i++){
    delete[] cache[i];
  }
  delete[] cache;
  return 0;
}
