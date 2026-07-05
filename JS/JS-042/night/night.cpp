#include<bits/stdc++.h>
using std::pair;
using std::make_pair;
typedef long long ll;
const int maxn=1e9+7;
ll cs,T,n,m,a[255],b[255];
void solve1(){//case 1,2
    for(int msk=0;msk<(1<<(n-m));msk++){
        std::deque<ll> q;
        for(int i=1;i<=n;i++)q.push_back(a[i]);
        for(int i=0;i<n-m;i++){
            if(msk>>i&1){
                ll x,y;
                y=q.back();q.pop_back();
                x=q.back();q.pop_back();
                q.push_front(x^y);
            }else{
                ll x,y;
                x=q.front(); q.pop_front();
                y=q.front(); q.pop_front();
                q.push_back(x^y);
            }
        }
        bool ok=1;
        for(int i=1;i<=m;i++){
            if(q[i-1]!=b[i]){
                ok=0;
            }
        }
        if(ok){
            std::cout<<"Yes"<<"\n";
            for(int i=0;i<n-m;i++){
                if(msk>>i&1)std::cout<<2<<' ';
                else std::cout<<1<<' ';
            }
            std::cout<<"\n";
            return ;
        }
    }
    std::cout<<"No"<<"\n";
}
void solve2(){//case 3
    ll ret=0;
    for(int i=1;i<=n;i++){
        ret^=a[i];
    }
    if(ret==b[1]){
        std::cout<<"Yes"<<"\n";
        for(int i=1;i<=n-m;i++){
            std::cout<<1<<' ';
        }
        std::cout<<"\n";
    }else{
        std::cout<<"No"<<"\n";
    }
}
void output(std::vector<ll> out_vec){
    std::cout<<"Yes"<<"\n";
    for(int i=0;i<(int)out_vec.size();i++){
        std::cout<<out_vec[i]<<' ';
    }
    std::cout<<"\n";
}
void solve3(){//case 4,5,6
    if(n<=15){
        solve1();
        return ;
    }
    ll all=0;
    for(int i=1;i<=n;i++){
        all^=a[i];
    }
    ll pre=0;
    for(int i=1;i<=n;i++){
        pre^=a[i];
        if(i%2==0&&(all^pre)==b[2]&&pre==b[1]){
            std::cout<<"Yes"<<"\n";
            for(int j=0;j<n-m;j++){
                std::cout<<1<<' ';
            }
            std::cout<<"\n";
            return ;
        }
    }
    std::cout<<"No"<<"\n";
    return ;
}
void solve4(){//7-11
    if(m<=3){
        if(n==m){
            std::cout<<"Yes"<<"\n"<<"\n";
        }else{
            std::cout<<"No"<<"\n";
        }
        return ;
    }
    for(int i=m;i>=m;i--){
        std::deque<ll> l,r;
        for(int j=i+1;j<=n;j++){
            r.push_back(a[i]);
        }
        bool op=0;
        std::vector<ll> out;
        while((int)l.size()>=2||(int)r.size()>=2){
            if(op==0){
                while((int)l.size()>=2){
                    ll x=l[0],y=l[1];
                    l.pop_front(); l.pop_front();
                    r.push_back(x^y);
                    out.push_back(1);
                }
            }else{
                while((int)r.size()>=2){
                    ll x,y;
                    y=r.back(); r.pop_back();
                    x=r.back(); r.pop_back();
                    l.push_front(x^y);
                    out.push_back(2);
                }
            }
            op^=1;
        }
        if((int)l.size()==0&&(int)r.size()==1){
            
        }
    }
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    std::ios::sync_with_stdio(false);
    std::cin.tie(0);
    std::cout.tie(0);
    std::cin>>cs>>T;
    while(T--){
        std::cin>>n>>m;
        for(int i=1;i<=n;i++){
            std::cin>>a[i];
        }
        for(int i=1;i<=m;i++){
            std::cin>>b[i];
        }
        if(cs==1||cs==2)solve1();
        else if(cs==3)solve2();
        else if(cs==4||cs==5||cs==6)solve3();
        else if(cs>=7&&cs<=11)solve4();
    }
    return 0;
}