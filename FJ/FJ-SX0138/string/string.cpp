#include<bits/stdc++.h>
using namespace std;
int c;
int val[2010],f[2010][2];
pair<int,int> pre[2010][2];
void solve(){
    int n,k;
    scanf("%d%d",&n,&k);
    string s;
    cin>>s;
    if(c>3){
        int m=1;
        while(1){
            if(m>=n-1)val[m]=(2*m-n+2)*(n-1)/2;
            else val[m]=m*(m+1)/2;
            if(val[m]>k){
                m--;
                break;
            }
            m++;
        }
        memset(f,0x3f,sizeof(f));
        pre[0][0]={-1,-1};
        f[0][0]=0;
        for(int i=1;i<=m;i++){
            for(int j=val[i];j<=k;j++){
                if(f[j][0]>f[j-val[i]][0]+1){
                    f[j][0]=f[j-val[i]][0]+1;
                    pre[j][0]={i,0};
                }
                if(f[j][1]>f[j-val[i]][1]+1){
                    f[j][1]=f[j-val[i]][1]+1;
                    pre[j][1]={i,1};
                }
                if(i>=n && f[j][1]>f[j-val[i]][0]+1){
                    f[j][1]=f[j-val[i]][0]+1;
                    pre[j][1]={i,0};
                }
            }
        }
        if(f[k][1]>1e9){
            puts("Impossible");
            return ;
        }
        int nowx=k,nowy=1;
        string ans="";
        while(1){
            pair<int,int> pp=pre[nowx][nowy];
            for(int i=1;i<=pp.first;i++)ans+='0';
            if(nowx==val[pp.first])break;
            ans+='1';
            nowx-=val[pp.first];
            nowy=pp.second;
        }
        cout<<ans<<endl;
        return ;
    }
    int len=n;
    while(len<=15){
        for(int i=0;i<(1<<len);i++){
            string t;
            for(int j=0;j<len;j++)t+=char(((i>>j)&1)+'0');
            int fl=0;
            for(int j=0;j<=len-n;j++)fl|=(t.substr(j,n)==s);
            if(!fl)continue;
            int cnt=0;
            for(int i=0;i<len;i++){
                for(int j=1;j<=len-i;j++)cnt+=(t.substr(i,j)<s);
            }
            if(cnt==k){
                cout<<t<<endl;
                goto end;
            }
        }
        len++;
    }
    end:
    if(len>15)puts("Impossible");
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int T;
    scanf("%d%d",&c,&T);
    while(T--)solve();
    return 0;
}
