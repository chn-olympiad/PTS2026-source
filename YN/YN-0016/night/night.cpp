#include<bits/stdc++.h>
#define inf 0x3f3f3f3f
typedef long long LL;
const int N=1e5+10;
namespace problem{
bool BEgin;
int n,m;
int a[N],b[N];
void bl(){
    int k=n-m;
    for(int o=0;o<(1<<k);o++){
        std::deque<int> d(n);
        for(int i=0;i<n;i++)d[i]=a[i+1];
        for(int j=0;j<k;j++){
            if((1<<j)&o){
                int x=d[0]^d[1];
                d.pop_front();
                d.pop_front();
                d.push_back(x);
            }else{
                int x=d.back();
                d.pop_back();
                x^=d.back();
                d.pop_back();
                d.push_front(x);
            }
        }
        //std::cerr<<o<<" "<<d.size()<<" ";
        int fg=1;
        for(int i=1;i<=m;i++){
            if(b[i]!=d[i-1])fg=0;
        }
        if(fg){
            std::cout<<"Yes\n";
            for(int j=0;j<k;j++){
                if((1<<j)&o){
                    std::cout<<"1 ";
                }else{
                    std::cout<<"2 ";
                }
            }
            std::cout<<"\n";
            return ;
        }
    }
    std::cout<<"No\n";
}
bool ENd;
void solve(){
    std::cerr<<(&ENd-&BEgin)/1024/1024;
    int C,T;
    std::cin>>C>>T;
    while(T--){
        std::cin>>n>>m;
        for(int i=1;i<=n;i++)std::cin>>a[i];
        for(int i=1;i<=m;i++)std::cin>>b[i];
        if(n<=16 && m<=16){
            bl();
        }else{
            int s=0;
            for(int i=1;i<=n;i++)s^=a[i];
            if(m==1 && s==b[1]){
                std::cout<<"Yes\n";
                for(int i=1;i<=n-m;i++){
                    std::cout<<"1 ";
                }
                std::cout<<"\n";
            }else{
                std::cout<<"No\n";
            }
        }
    }
}
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    std::ios::sync_with_stdio(0);
    std::cout.tie(0);
    std::cin.tie(0);

    problem::solve();
    return 0;
}
