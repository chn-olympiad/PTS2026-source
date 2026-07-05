#include<bits/stdc++.h>
#define reg register
#define ll long long
#define mp make_pair
#define pi pair<int,int>
#define db double
#define il inline
using namespace std;
il int read(){
    int x=0,f=1;char ch=getchar();
    while(ch<'0'||ch>'9')f=(ch=='-'?-1:f),ch=getchar();
    while(ch>='0'&&ch<='9')x=x*10+(ch-'0'),ch=getchar();
    return x*f;
}
il string reads(){
    string res="#";
    char ch=getchar();
    while(ch!='0'&&ch!='1')ch=getchar();
    while(ch=='0'||ch=='1')res+=ch,ch=getchar();
    return res;
}
const int inf=1e9;
int opt;
int calc(int x,int i){
    return ((x>>(i-1))&1);
}
void solve(){
    int n=read(),k=read();
    string s=reads();
    if(opt<=3){
        bool flag=0;
        for(reg int len=n;len<=15;len++){
            for(reg int i=0;i<(1<<len);i++){
                int res=0;bool ok=0;
                for(reg int l=1;l<=len;l++){
                    for(reg int r=l;r<=len;r++){
                        if(calc(i,r)>(s[r-l+1]-'0'))break;
                        if(calc(i,r)<(s[r-l+1]-'0')){
                            res+=len-r+1;
                            break;
                        }
                        if(r-l+1==n){ok=1;break;}
                        else res++;
                    }
                }
                if(ok&&res==k){
                    flag=1;
                    for(reg int j=1;j<=len;j++)
                        printf("%d",calc(i,j));
                    printf("\n");
                    break;
                }
            }
            if(flag)break;
        }
        if(!flag)printf("Impossible\n");
    }else if(opt<=6){
        k-=((n+1)*n/2-1);
        if(k<0){printf("Impossible\n");return;}
        for(reg int i=1;i<=n;i++)
            printf("0");
        while(k>0){
            if(k>=(n-1)*4){
                printf("0");
                k-=(n-1);
            }else{
                int ans=inf,mn=0;
                for(reg int j=0;j*(n-1)<=k;j++){
                    int res=j;
                    int now=k-(n-1)*j,pos=30;
                    while(now>0){
                        while(pos*(pos+1)/2>now)pos--;
                        now-=pos*(pos+1)/2;
                        res+=(1+pos);
                    }
                    if(res<ans){
                        ans=res;
                        mn=j;
                    }
                }
                for(reg int i=1;i<=mn;i++)
                    printf("0");
                k-=(n-1)*mn;
                int pos=30;
                while(k>0){
                    while(pos*(pos+1)/2>k)pos--;
                    k-=pos*(pos+1)/2;
                    printf("1");
                    for(reg int i=1;i<=pos;i++)
                        printf("0");
                }
            }
        }
        printf("\n");
    }
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    opt=read();
    int T=read();
    while(T--){solve();}
    return 0;
}
