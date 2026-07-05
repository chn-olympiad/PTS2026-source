#include <bits/stdc++.h>
#define ll long long
#define fin(str) freopen(str,"r",stdin)
#define fout(str) freopen(str,"w",stdout)
using namespace std;

const int maxn=205;
const int maxk=2e3+5;
const int inf=1e9;

int Tc,T,n,klim;
char ch[maxn];

int f[maxk],w[maxk],pre[maxk];

inline void solve(){
    scanf("%d%d%s",&n,&klim,ch+1);
    if (Tc>=1 && Tc<=3){
        for (int i=1;i<=15;i++){
            for (int S=0;S<(1<<i);S++){
                bool ok=false;
                for (int j=1;j+n-1<=i;j++){
                    int flag=true;
                    for (int k=j;k<=j+n-1;k++){
                        if (ch[k-j+1]-'0'!=((S>>(k-1))&1)){
                            flag=false;
                            break;
                        }
                    }
                    if (flag) ok=true;
                }
                if (!ok) continue;
                int cur=0;
                for (int j=1;j<=i;j++){
                    for (int k=j;k<=i && k<=j+n-1;k++){
                        int nw=((S>>(k-1))&1);
                        if (nw==ch[k-j+1]-'0'){
                            if (k!=j+n-1) cur++;
                        }else{
                            if (nw<ch[k-j+1]-'0'){
                                cur+=(i-k+1);
                            }else{

                            }
                            break;
                        }
                    }
                }
                //for (int j=1;j<=i;j++) printf("%d",(S>>(j-1))&1);
                //putchar('\n');
                //printf("#%d\n",cur);
                if (cur==klim){
                    for (int j=1;j<=i;j++) printf("%d",(S>>(j-1))&1);
                    putchar('\n');
                    return ;
                }
            }
        }
        printf("Impossible\n");
        return ;
    }
    if (Tc>=4 && Tc<=6){
        for (int i=klim;i>=1;i--){
            w[i]=0;
            for (int j=1;j<=min(n-1,i);j++){
                w[i]+=(i-j+1);
            }
        }
        for (int i=0;i<=klim;i++) f[i]=inf;
        for (int i=0;i<=klim;i++) pre[i]=0;
        f[0]=0;
        for (int i=1;i<=n;i++){
            for (int j=0;j+w[i]<=klim;j++){
                if (f[j]+(i+1)<f[j+w[i]]){
                    pre[j+w[i]]=i;
                    f[j+w[i]]=f[j]+(i+1);
                }
            }
        }
        int ans=inf,minp=0;
        for (int i=n;i<=klim;i++){
            if (w[i]>klim) break;
            if (f[klim-w[i]]+i<=ans){
                ans=f[klim-w[i]]+i;
                minp=i;
            }
        }
        if (ans==inf){
            printf("Impossible\n");
            return ;
        }else{
            int p=klim-w[minp];
            for (int i=1;i<=minp;i++) putchar('0');
            while (p){
                putchar('1');
                for (int i=1;i<=pre[p];i++) putchar('0');
                p=p-w[pre[p]];

            }
            putchar('\n');
            return ;
        }
    }
}

int main(){
    fin("string.in");
    fout("string.out");

    scanf("%d%d",&Tc,&T);
    while (T--) solve();

    return 0;
}
