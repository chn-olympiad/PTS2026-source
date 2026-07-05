//GZ-024 贵州省织金育才学校 宋载航 
#include<bits/stdc++.h>
#include<chrono>
using namespace std;
using ll=long long;
using db=double;
//mt19937 rd(chrono::system_clock::now().time_since_epoch().count());
char *p1,*p2,buf[1<<20];
#define nc() (p1==p2 && (p2=(p1=buf)+fread(buf,1,100000,stdin),p1==p2)?EOF:*p1++)
inline void read(ll &x){
    x=0;
    ll f=1;
    char c=nc();
    while(c<48||c>57){
        if(c=='-') f=-1;
        c=nc();
    }
    while(c>=48&&c<=57){
        x=(x<<3)+(x<<1)+(c^48);
        c=nc();
    }
    x*=f;
}
inline void write(ll x){
    if(x<0) x=-x,putchar('-');
    if(x>9) write(x/10);
    putchar(x%10^48);
}
const ll N=259;
ll c,t;
ll n,m,a[N],b[N],d;
bool gl=0;
deque<ll> dq;
bitset<N> vis;
void BF(ll x){
    if(gl) return;
    if(x==d+1){
        ll pp=1;
        bool fl=0;
        for(int i=1;i<=m;i++){
//            cout<<dq[i-1]<<" GGGG "<<b[i]<<"\n";
            if(dq[i-1]!=b[i]){
                fl=1;
                break;
            }
        }
        if(!fl){
            gl=1;
            cout<<"Yes\n";
            for(int i=1;i<=d;i++){
                if(vis[i]){
                    cout<<2<<" ";
                }
                else{
                    cout<<1<<" ";
                }
            }
            cout<<"\n";
        }
        return ;
    }
    ll ls1=dq.front();
    dq.pop_front();
    ll ls2=dq.front();
    dq.pop_front();
//    cout<<"FG "<<ls1<<" "<<ls2<<"\n";
    dq.push_back(ls1^ls2);
    vis[x]=0;
    BF(x+1);
    dq.pop_back();
    dq.push_front(ls2);
    dq.push_front(ls1);
    if(gl) return;
    ls1=dq.back();
    dq.pop_back();
    ls2=dq.back();
    dq.pop_back();
//    cout<<"FK "<<ls1<<" "<<ls2<<"\n";
    dq.push_front(ls1^ls2);
    vis[x]=1;
    BF(x+1);
    dq.pop_front();
    dq.push_back(ls2);
    dq.push_back(ls1);
    vis[x]=0;
    if(gl) return;
}
inline void solve(){
    gl=0;
    vis.reset();
    while(dq.size()){
        dq.pop_front();
    }
    cin>>n>>m;
    for(int i=1;i<=n;i++){
        cin>>a[i];
        dq.push_back(a[i]);
    }
    for(int i=1;i<=m;i++){
        cin>>b[i];
    }
    d=n-m;
    if(d>=1&&d<=20){
        BF(1);
        if(!gl){
            cout<<"No\n";
        }
    }
    else{
        cout<<"Yes\n\n";
    }
}
signed main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
    cin>>c>>t;
    while(t--) solve();
    return 0;
}
/*
0 1
3 2
3 4 2
6 3
*/
