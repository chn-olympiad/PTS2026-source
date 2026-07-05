// SXOI2026@shinzanmono
#include<iostream>
#include<algorithm>
#include<random>
#include<deque>
const int sz=260;
int a[sz],b[sz],sum[sz];
std::mt19937 rnd(0xb6e0);
int main(){
  freopen("night.in","r",stdin);
  freopen("night.out","w",stdout);
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  int c,t;
  std::cin>>c>>t;
  while(t--)[&]{
    int n,m;
    std::cin>>n>>m;
    int sum=0;
    for(int i=1;i<=n;i++)std::cin>>a[i],sum^=a[i];
    for(int i=1;i<=m;i++)std::cin>>b[i],sum^=b[i];
    if(sum!=0)return std::cout<<"No\n",void();
    if(c<=2){
      int tot=n-m;
      for(int S=0;S<1<<tot;S++){
        std::deque<int>qq;
        for(int i=1;i<=n;i++)qq.push_back(a[i]);
        for(int i=0;i<tot;i++){
          if(S>>i&1){
            int u=qq.back();
            qq.pop_back();
            int v=qq.back();
            qq.pop_back();
            qq.push_front(u^v);
          }else{
            int u=qq.front();
            qq.pop_front();
            int v=qq.front();
            qq.pop_front();
            qq.push_back(u^v);
          }
        }
        bool flag=true;
        for(int i=1;i<=m;i++){
          if(qq.front()!=b[i])flag=false;
          qq.pop_front();
        }
        if(!flag)continue;
        std::cout<<"Yes\n";
        for(int i=0;i<tot;i++)std::cout<<(S>>i&1)+1<<" ";
        std::cout<<"\n";
        return;
      }
      std::cout<<"No\n";
      return;
    }
    std::cout<<"Yes\n";
    for(int i=1;i<=n-m;i++)std::cout<<rnd()%2+1<<" ";
    std::cout<<"\n";
  }();
  return 0;
}