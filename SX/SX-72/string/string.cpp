// SXOI2026@shinzanmono
#include<iostream>
#include<algorithm>
#include<vector>
bool cmp(std::string s,std::string t){
  int n=std::min(s.size(),t.size());
  for(int i=0;i<n;i++)
    if(s[i]!=t[i])return s[i]<t[i];
  return s.size()<t.size();
}
int main(){
  freopen("string.in","r",stdin);
  freopen("string.out","w",stdout);
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  int c,t;
  std::cin>>c>>t;
  while(t--)[&]{
    int n,k;
    std::string s;
    std::cin>>n>>k>>s;
    if(c>=1&&c<=3){
      auto check=[&](std::string t){
        int cnt=0,n=t.size();
        for(int l=0;l<n;l++)
          for(int r=l;r<n;r++)
            if(cmp(t.substr(l,r-l+1),s))cnt++;
        return cnt==k;
      };
      if(check(s))return std::cout<<s<<"\n",void();
      for(int i=n+1;i<=15;i++){
        std::string t(i,'0');
        for(int S=0;S<(1<<15);S++){
          for(int j=0;j<i;j++)t[j]=((S>>j)&1)+'0';
          if(check(t))return std::cout<<t<<"\n",void();
        }
      }
      std::cout<<"Impossible\n";
      return;
    }
    if(c>=4&&c<=6){
      if((n+2)*(n-1)/2>k)return std::cout<<"Impossible\n",void();
      std::vector<int>f(k+1,2*k+1),g(k+1,0);
      f[0]=0;
      std::string ans;
      for(int i=2;i<=k;i++){
        int w=i<n?(i-1)*i/2:(n-1)*(2*i-n)/2;
        if(w>k)break;
        for(int j=0;j<=k-w;j++)
          if(f[j+w]>f[j]+i)f[j+w]=f[j]+i,g[j+w]=j;
      }
      int cur=k;
      while(cur!=0)ans+="1"+std::string(f[cur]-f[g[cur]]-1,'0'),cur=g[cur];
      std::cout<<ans.substr(1)<<"\n";
      return;
    }
    if(c>=7&&c<=9){
      int ca=k,cb=k,cc=k;
      for(int A=1;A*A<=2*k;A++){
        for(int C=1;C*C<=2*k;C++){
          for(int B=n;B<=2*k+(n+2)*(n-1);B++){
            if(A+B+C>=ca+cb+cc)continue;
            if((n-1)*(2*B+2*C-n+2)+A*(A+2*B+2*C+1)+C*(C+1)==2*k)ca=A,cb=B,cc=C;
          }
        }
      }
      if(ca==k&&cb==k&&cc==k)std::cout<<"Impossible\n";
      else std::cout<<std::string(ca,'0')+std::string(cb,'1')+std::string(cc,'0')<<"\n";
      return;
    }
    std::cout<<"Impossible\n";
  }();
  return 0;
}