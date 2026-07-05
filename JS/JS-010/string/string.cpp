#include <bits/stdc++.h>
#define F(i,l,r) for(int i=(l);i<=(r);i++)
#define DF(i,l,r) for(int i=(l);i>=(r);i--)
#define SZ(x) (int)x.size()-1
#define all(x) x.begin(),x.end()
#define ms(x,y) memset(x,y,sizeof(x))
#define pb push_back
using namespace std;
typedef long long LL;
typedef unsigned long long ull;
typedef pair<int,int> pii;
template<typename T> void chkmin(T &x,T y){ x=min(x,y);}
template<typename T> void chkmax(T &x,T y){ x=max(x,y);}
const int N=205,M=3005;
int n,m,ne[N],to[N][2],val1[N],val2[N],val3[N];
struct PRV{ short i,j,k;bool o,dig;}prv[N][80][M][2];
bool tag[N][80][M][2];
struct Info{ short i,j,k;bool o;};
string s;
void work(){
    cin>>n>>m>>s;
    if(s=="0"){ cout<<"Impossible\n";return;}
    s=" "+s;
    int j=0;
    F(i,2,n){
        while(j&&s[i]!=s[j+1]) j=ne[j];
        if(s[i]==s[j+1]) j++;
        ne[i]=j;
    }
    F(i,0,n){
        int cur=i;
        while(cur&&s[cur+1]=='1') cur=ne[cur];
        if(s[cur+1]=='0') cur++;
        to[i][0]=cur;
        cur=i;
        while(cur&&s[cur+1]=='0') cur=ne[cur];
        if(s[cur+1]=='1') cur++;
        to[i][1]=cur;
    }
    F(i,1,n){
        val1[i]=val2[i]=val3[i]=0;
        int cur=i;
        while(cur) val1[i]+=(cur<n-1||s[n]=='1'),val2[i]+=s[cur+1]=='1',val3[i]++,cur=ne[cur];
    }
    ms(tag,0);
    vector<Info> stat;stat.pb({0,0,0,0}),tag[0][0][0][0]=1;
    for(int len=1;;len++){
        int p=len&1,q=!p;
        vector<Info> nwst;
        int edi=-1,edj,edk,edo;
        F(_,0,SZ(stat)){
            short i=stat[_].i,j=stat[_].j,k=stat[_].k;bool o=stat[_].o;
            short nwi=to[i][0];bool nwo=o;
            if(nwi==n) nwi=ne[nwi],nwo=1;
            short nwj=j+val2[i]+(s[1]=='1'),nwk=k+j+1+val1[i];
            if(nwj<80&&nwk<=m&&!tag[nwi][nwj][nwk][nwo]){
                prv[nwi][nwj][nwk][nwo]={i,j,k,o,0};
                tag[nwi][nwj][nwk][nwo]=1;
                nwst.pb({nwi,nwj,nwk,nwo});
                if(nwk==m&&nwo) edi=nwi,edj=nwj,edk=nwk,edo=nwo;
            }
            nwi=to[i][1],nwo=o;
            if(nwi==n) nwi=ne[nwi],nwo=1;
            nwj=j,nwk=k+nwj+val3[nwi];
            if(nwj<80&&nwk<=m&&!tag[nwi][nwj][nwk][nwo]){
                prv[nwi][nwj][nwk][nwo]={i,j,k,o,1};
                tag[nwi][nwj][nwk][nwo]=1;
                nwst.pb({nwi,nwj,nwk,nwo});
                if(nwk==m&&nwo) edi=nwi,edj=nwj,edk=nwk,edo=nwo;
            }
        }
        if(nwst.empty()){ cout<<"Impossible\n";return;}
        swap(stat,nwst);
        if(edi!=-1){
            string ans="";
            while(edi||edj||edk||edo){
                short nwi=prv[edi][edj][edk][edo].i,nwj=prv[edi][edj][edk][edo].j,nwk=prv[edi][edj][edk][edo].k;
                bool nwo=prv[edi][edj][edk][edo].o,dig=prv[edi][edj][edk][edo].dig;
                ans+=char(dig+'0'),edi=nwi,edj=nwj,edk=nwk,edo=nwo;
            }
            reverse(all(ans));
            cout<<ans<<'\n';return;
        }
    }
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int tid,T;cin>>tid>>T;
    while(T--) work();
    return 0;
}
