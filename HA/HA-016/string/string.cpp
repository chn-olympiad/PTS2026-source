#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
inline ll read(){
    ll n=0; int f=1;
    char c=getchar();
    while(c<'0'||c>'9') {if(c=='-') f=-1; c=getchar();}
    while(c>='0'&&c<='9') n=(n<<1)+(n<<3)+c-'0',c=getchar();
    return n*f;
}
const int N=205;
int n,k;
char ch[N];
namespace Sub_A{
    void solve(){
        int s=0;
        for(int i=1;i<=n;i++) s=s*2+ch[i]-'0';
        const int mask_n=(1<<n)-1;
        for(int len=n;len<=15;len++){
            for(int t=0;t<1<<len;t++){
                bool app=false;
                for(int p=0;p<=len-n;p++) if((t>>p&mask_n)==s) {app=true; break;}
                if(!app) continue;
                int cnt=0;
                for(int l=len-1;l>=0;l--){
                    bool type=0;
                    for(int r=l;r>=0;r--){
                        int x=(t>>r&1);
                        int y=(l-r+1<=n ? ch[l-r+1]-'0' : 1);
                        if(l-r+1<=n) {if(type==0&&x>y) break; if(x<y) type=1;}
                        if(l-r+1==n&&type==0) break;
                        cnt++;
                    }
                }
                if(cnt==k){
                    for(int i=len-1;i>=0;i--) putchar((t>>i&1)+'0');
                    putchar('\n');
                    return;
                }
            }
        }
        printf("Impossible\n");
        return;
    }
}
namespace Sub_B{
    int f[3005],pre[3005];
    int val[3005];
    void solve(){
        if(n==1){
            printf("Impossible\n");
            return;
        }
        int top=0;
        for(int i=1;;i++,top++){
            val[i]=0;
            for(int j=1;j<=i;j++) val[i]+=min(j+n-2,i)-j+1;
            if(val[i]>k) break;
        }
        if(top<n){
            printf("Impossible\n");
            return;
        }
        memset(f,0x3f,sizeof(f));
        for(int i=n;i<=top;i++){
            f[val[i]]=i;
            pre[val[i]]=i;
        }
        for(int i=val[n];i<k;i++){
            for(int len=1;len<=top;len++){
                int j=i+val[len];
                if(j>k) break;
                if(f[j]>f[i]+len+1){
                    f[j]=f[i]+len+1;
                    pre[j]=len;
                }
            }
        }
        assert(f[k]!=0x3f3f3f3f);
        int i=k;
        while(i){
            int len=pre[i];
            for(int i=1;i<=len;i++) printf("0");
            i=i-val[len];
            if(i) printf("1");
        }
        putchar('\n');
    }
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int tc=read(),T=read();
    while(T--){
        n=read(),k=read();
        scanf("%s",ch+1);
        if(tc>=1&&tc<=3){
            Sub_A::solve();
            continue;
        }
        if(tc>=4&&tc<=6 || true){
            Sub_B::solve();
            continue;
        }
    }

    return 0;
}