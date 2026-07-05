#include<bits/stdc++.h>
using std::pair;
using std::make_pair;
typedef long long ll;
const int maxn=1e9+7;
ll cs,T,n,m;
std::string s;
void solve1(){//case 1,2,3
    for(int len=n;len<=15;len++){
        for(int msk=0;msk<(1<<len);msk++){
            std::string t;
            for(int i=0;i<len;i++){
                if(msk>>i&1)t.push_back('1');
                else t.push_back('0');
            }
            bool ok=0;
            for(int i=0;i<=len-n;i++){
                if(t.substr(i,n)==s){
                    ok=1;
                }
            }
        //    std::cout<<t<<"\n";
         //   if(t=="011100")std::cout<<ok<<"\n";
            if(!ok)continue;
            ll sum=0;
            for(int i=0;i<len;i++){
                bool fl=0;
                for(int j=i,k=0;j<len;j++,k++){
                    if(k>=n){
                        sum++;
                   //     std::cout<<"add 2 "<<i<<' '<<j<<"\n";
                        continue;
                    }
                    if(t[j]<s[k]){
                        fl=1;
                    }else if(t[j]>s[k]&&!fl){
                        break;
                    }
                    if(k==n-1&&!fl)break;
                 //   if(t=="10")std::cout<<"add "<<i<<' '<<j<<"\n";
                    sum++;
                }
            }
          //  if(t=="0101")std::cout<<sum<<"\n";
            if(sum==m){
                std::cout<<t<<"\n";
                return ;
            }
        }
    }
    std::cout<<"Impossible"<<"\n";
}
ll calc(ll len){
    if(len<n){
        return len*(len+1)/2;
    }else{
        return (n-1)*n/2+(len-n+1)*(n-1);
    }
}
void checker(std::string chk){
    ll sum=0;
    for(int i=0;i<(int)chk.size();i++){
        bool fl=0;
        for(int j=i,k=0;j<(int)chk.size();j++,k++){
            if(k>=n){
                sum++;
                continue;
            }
            if(chk[j]<s[k]){
                fl=1;
            }else if(chk[j]>s[k]&&!fl){
                break;
            }
            if(k==n-1&&!fl)break;
            sum++;
        }
    }
  //  std::cout<<sum<<"\n";
    assert(sum==m);
}
ll dp[2222],f[2222];
void solve2(){//4,5,6
    if(calc(n)>m){
        std::cout<<"Impossible"<<"\n";
        return ;
    }
    memset(dp,0x3f,sizeof(dp));
    for(int i=n;calc(i)<=m;i++){
        ll tmp=calc(i);
        dp[tmp]=i+1;
        f[tmp]=i;
    }
    for(int i=1;i<=m;i++){
        for(int j=1;calc(j)+i<=m;j++){
            ll tmp=calc(j);
            if(dp[tmp+i]>dp[i]+j+1){
                f[tmp+i]=j;
            }
            dp[tmp+i]=std::min(dp[tmp+i],dp[i]+j+1);
        }
    }
    std::string t;
    ll nw=m;
    while(nw>0){
        t.push_back('1');
        for(int i=0;i<f[nw];i++){
            t.push_back('0');
        }
        nw-=calc(f[nw]);
    }
    std::reverse(t.begin(),t.end());
    t.pop_back();
    std::cout<<t<<"\n";
  //  std::cout<<t.size()<<"\n";
  //  checker(t);
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    std::ios::sync_with_stdio(false);
    std::cin.tie(0);
    std::cout.tie(0);
    std::cin>>cs>>T;
    while(T--){
        std::cin>>n>>m;
        std::cin>>s;
        if(cs<=3&&cs>=1)solve1();
        else if(cs>=4&&cs<=6)solve2();
    }
    return 0;
}