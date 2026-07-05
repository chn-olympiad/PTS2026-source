#include<bits/stdc++.h>
using namespace std; using LL=long long; using LD=long double;
#define f(i,a,b) for(int i=(a),E##i=(b);i<=E##i;++i)
#define fr(i,a,b) for(int i=(a),E##i=(b);i>=E##i;--i)
#define fu(i,a,b) for(int i=(a),E##i=(b);i<E##i;++i)
constexpr LL LINF=0x3f3f3f3f3f3f3f3f;
constexpr int INF=0x3f3f3f3f;
void freo(string name){
    freopen((name+".in").c_str(),"r",stdin);
    freopen((name+".out").c_str(),"w",stdout);
}
int main(){
    freo("night");
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    int c,t;cin>>c>>t;
    while(t--){
        int n,m;cin>>n>>m;
        deque<int>a(n),b(m);
        for(int &x:a)cin>>x;
        for(int &x:b)cin>>x;
        if(m==1&&n>=16){
            int xr=0;
            for(int x:a)xr^=x;
            if(xr==b[0]){
                cout<<"Yes\n";
                fu(i,1,n)cout<<"1 ";
                cout<<endl;
            }else {
                cout<<"No\n";
            }
            continue;
        }
        int len=n-m;
        bool flag=true;
        fu(s,0,1<<len){
            auto v=a;
            fu(j,0,len){
                if(s>>j&1){
                    int x1=v.front();v.pop_front();
                    int x2=v.front();v.pop_front();
                    v.emplace_back(x1^x2);
                }else {
                    int x1=v.back();v.pop_back();
                    int x2=v.back();v.pop_back();
                    v.emplace_front(x1^x2);
                }
            }
            if(v==b){
                cout<<"Yes\n";
                fu(j,0,len){
                    int k=2-(s>>j&1);
                    cout<<k<<' ';
                }
                cout<<endl;
                flag=false;
                break;
            }   
        }
        if(flag)cout<<"No\n";
    }
}