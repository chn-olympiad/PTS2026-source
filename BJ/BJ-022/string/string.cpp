#include<bits/stdc++.h>
using namespace std;
const int N=210,M=3010;
int subid,n,k;
string s;
namespace sub1{
int calc(string str){
    int len=str.length(),cnt=0;
    for(int i=0;i<len;i++){
        string tmp="";
        for(int j=i;j<len;j++){
            tmp+=str[j];if(tmp<s) cnt++;
        }
    }return cnt;
}
int calc2(string str){
    int len=str.length(),cnt=0;
    for(int i=0;i<len;i++){
        string tmp="";
        for(int j=i;j<len;j++){
            tmp+=str[j];if(tmp==s) cnt++;
        }
    }return cnt;
}
void main(){
    int lim=15;
    for(int len=1;len<=lim;len++){
        int U=(1<<len)-1;
        bool ok=0;string res="";
        for(int j=0;j<=U;j++){
            string str="";
            for(int i=0;i<len;i++){
                if((j>>i)&1) str+='1';else str+='0';
            }
            if(calc(str)==k&&calc2(str)!=0){
                ok=1;res=str;
            }
        }
        if(ok){
            cout<<res<<'\n';return ;
        }
    }cout<<"Impossible\n";
}
}
namespace sub2{
int f[M][M][2];pair<int,int> pre[M][M][2];
#define mk make_pair
int v[M];
int calc(int len){
    int res=0;
    for(int i=1;i<=len;i++){
        res+=min(i,n-1);
    }return res;
}
void main(){
    memset(f,0x3f,sizeof(f));
    int lim=max(n,k);
    for(int i=1;i<=lim;i++) v[i]=calc(i);
    f[0][0][0]=0;
    for(int i=1;i<=lim;i++){
        int o=(i>=n);
        for(int j=0;j<=k;j++){
            if(f[i-1][j][0]<f[i][j][0]){
                f[i][j][0]=f[i-1][j][0];
                pre[i][j][0]=mk(i-1,-(j+1));
            }
            if(f[i-1][j][1]<f[i][j][1]){
                f[i][j][1]=f[i-1][j][1];
                pre[i][j][1]=mk(i-1,(j+1));
            }
        }
        for(int j=0;j+v[i]<=k;j++){
            if(f[i][j][0]+(i+1)<f[i][j+v[i]][o]){
                f[i][j+v[i]][o]=f[i][j][0]+(i+1);
                pre[i][j+v[i]][o]=mk(i,-(j+1));
            }
            if(f[i][j][1]+(i+1)<f[i][j+v[i]][o|1]){
                f[i][j+v[i]][o|1]=f[i][j][1]+(i+1);
                pre[i][j+v[i]][o|1]=mk(i,(j+1));
            }
        }
    }
    if(f[lim][k][1]>=1e9){
        cout<<"Impossible\n";
    }else{
        int x=k,y=1,pos=lim;
        string str="";
        while(pos){
            int v=pre[pos][x][y].second,np=pre[pos][x][y].first;
            int nx=abs(v)-1,ny=(v>0)?1:0;
            int dif=f[pos][x][y]-f[pos-1][nx][ny];
            if(dif){
                for(int i=1;i<dif;i++) str+='0';str+='1';
            }x=nx,y=ny;pos=np;
        }str.pop_back();cout<<str<<'\n';
    }
}
}
void slv(){
    cin>>n>>k>>s;
    if(subid<=3){
        sub1::main();
    }else if(subid<=6){
        sub2::main();
    }else{
        sub1::main();
    }
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int t;cin>>subid>>t;
    while(t--) slv();
    return 0;
}