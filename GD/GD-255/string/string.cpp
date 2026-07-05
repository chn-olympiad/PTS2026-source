#include<bits/stdc++.h>
using namespace std;
namespace sub1_3{
    const int N=205;
    char s[N];
    char t[N];
    bool check(char *s1,char *s2,int n,int m){
        for(int i=0;i<min(n,m);i++)
            if(s1[i]!=s2[i]) return s1[i]<s2[i];
        return n<m;
    }
    void solve(){
        int n,k;
        cin>>n>>k;
        scanf("%s",s+1);
        for(int len=n;len<=15;len++){
            for(int x=0;x<=len-n;x++){
                int y=len-n-x;
                for(int nx=0;nx<(1<<x);nx++)
                    for(int ny=0;ny<(1<<y);ny++){
                        for(int i=1;i<=x;i++)
                            t[i]=((nx>>(i-1))&1)+'0';
                        for(int i=x+1,j=1;j<=n;i++,j++)
                            t[i]=s[j];
                        for(int i=x+n+1,j=0;i<=len;i++,j++)
                            t[i]=((ny>>j)&1)+'0';
                        int cnt=0;
                        for(int l=1;l<=len;l++){
                            int p=len+1;
                            for(int i=l,j=1;i<=len&&j<=n;i++,j++){
                                if(t[i]!=s[j]){
                                    p=i;
                                    break;
                                }
                            }
                            if(p==len+1){
                                cnt+=min(len-l+1,n-1);
                                continue;
                            }
                            if(t[p]<s[p-l+1]) cnt+=len-l+1;
                            else cnt+=p-l;
                        }
                        if(cnt==k){
                            for(int i=1;i<=len;i++)
                                putchar(t[i]);
                            putchar('\n');
                            return;
                        }
                    }
            }
        }
        printf("Impossible\n");
    }
}
namespace sub4_6{
    const int N=2005;
    int f[N];
    int g[N],path[N];
    char s[N];
    void solve(){
        int n,k;
        scanf("%d%d",&n,&k);
        scanf("%s",s+1);
        for(int i=1;i<n;i++)
            f[i]=i*(i+1)/2;
        for(int i=n;i<=k;i++)
            f[i]=f[i-1]+n-1;
        for(int i=0;i<=k;i++) g[i]=n*k;
        for(int i=n;f[i]<=k;i++)
            g[f[i]]=i,path[f[i]]=i;
        for(int i=1;i<=k;i++){
            for(int j=1;f[j]<=i;j++){
                int cur=g[i-f[j]]+j+1;
                if(cur<g[i]) g[i]=cur,path[i]=j;
            }
        }
        if(g[k]==n*k){
            printf("Impossible\n");
            return;
        }
        vector<int>rec;
        int x=k;
        while(x){
            int z=path[x];
            rec.push_back(z);
            x=x-f[z];
        }
        int len=rec.size();
        for(int i=0;i<len-1;i++){
            for(int j=1;j<=rec[i];j++) putchar('0');
            putchar('1');
        }
        for(int j=1;j<=rec[len-1];j++) putchar('0');
        putchar('\n');
    }
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,t;
    cin>>c>>t;
    for(;t;--t){
        if(c>=4&&c<=6) sub4_6::solve();
        else sub1_3::solve();
    }
}