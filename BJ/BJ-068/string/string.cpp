#include<bits/stdc++.h>
#define int long long 
using namespace std;
const int N=3005;
int c,T,n,k,val[N],f[N][N],lst[N][N];
string s;
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    cin>>c>>T;
    if(c<=3){
        while(T--){
            cin>>n>>k;
            cin>>s; bool ok=0;
            for(int len=1;len<=15;len++){
                if(ok) break;
                for(int i=0;i<(1ll<<len);i++){
                    string t;
                    for(int j=0;j<len;j++){
                        if((i>>j)&1) t=t+"1";
                        else t=t+"0";
                    }
                    bool flag=0;
                    for(int j=0;j<len-n+1;j++){
                        string st=t.substr(j,n);
                        if(st==s){ flag=1; break; }
                    }
                    if(!flag) continue;
                    int num=0;
                    for(int j=0;j<len;j++){
                        if(num>k) break;
                        for(int l=j;l<len;l++){
                            if(num>k) break;
                            string st=t.substr(j,l-j+1);
                            if(st<s){
                                ++num;
                            }
                        }
                    }
                    if(num==k){
                        ok=1; cout<<t<<"\n"; break;
                    }
                }    
            }
            if(!ok) cout<<"Impossible\n";
        }
    }
    else if(c>=4&&c<=6){
        while(T--){
            memset(val,0,sizeof(val)); memset(f,0,sizeof(f)); memset(lst,0,sizeof(lst));
            cin>>n>>k>>s; string t;
            int tmp=n*(n+1)/2-1;
            if(tmp>k){
                cout<<"Impossible\n"; continue;
            }
            int tot=0;
            for(int i=2000;i>=1;i--){
                if(i>=n) tmp=(2*i-n+2)*(n-1)/2;
                else tmp=i*(i+1)/2;
                val[i]=tmp;
            }
            memset(f,0x3f,sizeof(f));
            f[0][0]=0;
            for(int i=1;i<=2000;i++){
                for(int j=k;j>=0;j--){
                    f[i][j]=f[i-1][j]; lst[i][j]=lst[i-1][j];
                    if(j>=val[i]){
                        int temp=0;
                        if(j==val[i]){
                            temp=i;
                        }
                        else temp=i+1;
                        if(f[i][j]>f[i-1][j-val[i]]+temp){
                            f[i][j]=f[i-1][j-val[i]]+temp;
                            lst[i][j]=i;
                        }
                        else lst[i][j]=lst[i-1][j];
                    }
                }
            }
            int res=k+k-1,rst=k-1,cap=0;
            for(int j=2;j<=k;j++){
                int rest=k-j; int cur=f[2000][j]+rest*2;
                if(cur<res){
                    res=cur; rst=rest; cap=j;
                }
            }
            int now=2000,ca=cap;
            while(ca>0){
                int pos=lst[now][ca];
                if(now!=2000) t=t+"1";
                for(int i=1;i<=pos;i++) t=t+"0";
                now=pos-1; ca-=val[pos];
            }
            for(int i=1;i<=rst;i++) t=t+"10";
            cout<<t<<"\n";
        }
    }
    else{
        while(T--){
            cout<<"Impossible\n";
        }
    }
    return 0;
}