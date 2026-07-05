#include<bits/stdc++.h>
#define LL long long
#define fr(x) freopen(#x".in","r",stdin);freopen(#x".out","w",stdout);
using namespace std;
const int N=5005;
int id,T,n,k;
string S;
inline bool chk(string A){
    int m=A.size();LL ans=0;
    bool O=0;
    for(int i=0;i<m;i++){
        int d=min(m-i,n),L=0;
        while(L+1<=d&&S[L]==A[i+L]) L++;
        O|=(L==n);
        ans+=max(L-(L==n),0);
        if(L==n||L==m-i) continue;
        if(A[L+i]<S[L]) ans+=m-(i+L);
    }


    // if(ans==k) cout<<"Yes\n";
    // else cout<<"No\n";

    return O&&ans==k;
}
namespace sol1
{
    int c[N],f[N][2],w[N][2];
    pair<int,int>pre[N][2];
    inline void sol(){
        if(n==1) return cout<<"Impossible\n",void();
        for(int i=1;i<=4000;i++) c[i]=c[i-1]+min(n-1,i);
        memset(f,0x3f,sizeof(f));
        f[0][0]=0;
        for(int i=1;i<=k;i++){
            for(int j=1;c[j]<=i;j++){
                for(int o:{0,1}){
                    int x=f[i-c[j]][o]+j+1,&y=f[i][o|(j>=n)];
                    if(x<y) y=x,w[i][o|(j>=n)]=j,pre[i][o|(j>=n)]={i-c[j],o};
                }
            }
        }
        if(f[k][1]>1e9) return cout<<"Impossible\n",void();
        int x=k,y=1;string S="";
        while(x){
            auto [u,v]=pre[x][y];
            for(int i=1;i<=w[x][y];i++) S+='0';S+='1';
            x=u,y=v;
        }
        S.pop_back();reverse(S.begin(),S.end());
        cout<<S<<"\n";
    }
}
int main()
{
    fr(string)
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);cin>>id>>T;
    while(T--){
        cin>>n>>k>>S;
        if(id<=3){
            bool o=0;
            for(int d=1;d<=15&&!o;d++){
                for(int S=0;S<(1<<d);S++){
                    string A="";
                    for(int i=0;i<d;i++) A+=((S>>i&1)+'0');
                    if(chk(A)){o=1;cout<<A<<"\n";break;}
                }
            }
            if(!o) cout<<"Impossible\n";
            continue;
        }
        if(id<=6){sol1::sol();continue;}
        
    }
    
    return 0;
}