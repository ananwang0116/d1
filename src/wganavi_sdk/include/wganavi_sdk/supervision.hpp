#pragma once
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <string>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
namespace wganavi {
inline double steady_s() {return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();}
inline bool supervisor_ok() {
  const char *checked=std::getenv("WGANAVI_EXCLUSIVE_CHECKED"), *pid=std::getenv("WGANAVI_SUPERVISOR_PID"), *path=std::getenv("WGANAVI_SUPERVISOR_HEARTBEAT");
  if (!checked || std::string(checked)!="1" || !pid || !path) return false;
  char *end=nullptr;long expected=std::strtol(pid,&end,10);if (!end||*end||expected<=1) return false;
  // The manager may be an ancestor of ros2 launch rather than direct parent.
  bool ancestor=false;pid_t p=getppid();
  for (int i=0;i<32 && p>1;i++) {
    std::string root="/proc/"+std::to_string(p);struct stat ps{};
    if (stat(root.c_str(),&ps)!=0||ps.st_uid!=getuid()) return false;
    if (p==expected) {ancestor=true;break;}
    std::ifstream f(root+"/stat");std::string line;std::getline(f,line);
    auto close=line.rfind(')');if(close==std::string::npos)return false;
    std::istringstream in(line.substr(close+2));char state;pid_t parent;
    if(!(in>>state>>parent))return false;p=parent;
  }
  if(!ancestor)return false;
  int fd=open(path,O_RDONLY|O_NOFOLLOW|O_NONBLOCK|O_CLOEXEC);if(fd<0)return false;
  struct stat st{};bool good=fstat(fd,&st)==0 && S_ISREG(st.st_mode) && st.st_uid==getuid() && (st.st_mode&0777)==0600;
  char buf[128]{};ssize_t n=good?read(fd,buf,sizeof(buf)-1):-1;close(fd);
  if(n<=0)return false;char *tail=nullptr;double stamp=std::strtod(buf,&tail);
  while(tail && (*tail=='\n'||*tail==' '))++tail;
  double age=steady_s()-stamp;
  return tail&&tail!=buf&&!*tail&&std::isfinite(stamp)&&age>=0&&age<1.;
}
}
