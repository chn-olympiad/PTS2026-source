#include<bits/stdc++.h>
using namespace std;
const int N=205,M=5e3+5;
int sid,T,n,k,f[M][2],g[M];
pair<int,int>pre[M][2];
char s[N],t[N],ans[M];
bool dfs(int m,int x){
    if(x>m){
        bool dd=0;
        for(int i=1;i<=m-n+1;++i){
            bool flag=1;
            for(int j=i;j<i+n;++j)
                if(s[j-i+1]!=t[j]){
                    flag=0;
                    break;
                }
            if(flag){
                dd=1;
                break;
            }
        }
        if(!dd)return 0;
        int sum=0;
        for(int i=1;i<=m;++i){
            int z=m+1;
            for(int j=i;j<=i+n-1;++j){
                if(t[j]<s[j-i+1]){
                    z=j;
                    break;
                }
                if(t[j]>s[j-i+1])break;
                if(j!=i+n-1)sum++;
            }
            // if(m==4&&t[1]=='0'&&t[2]=='1'&&t[3]=='0'&&t[4]=='1')cout<<"  "<<i<<' '<<z<<endl;
            sum+=m-z+1;
        }
        // if(m==4&&t[1]=='0'&&t[2]=='1'&&t[3]=='0'&&t[4]=='1')cout<<sum<<endl;
        if(sum!=k)return 0;
        printf("%s\n",t+1);
        return 1;
    }
    t[x]='0';
    if(dfs(m,x+1))return 1;
    t[x]='1';
    if(dfs(m,x+1))return 1;
    return 0;
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    scanf("%d%d",&sid,&T);
    while(T--){
        scanf("%d%d%s",&n,&k,s+1);
        g[0]=0;
        for(int i=1;i<M;++i)
            if(i<n)g[i]=g[i-1]+i;
            else g[i]=g[i-1]+n-1;
        if(sid<=3){
            for(int i=1;i<=15;++i)t[i]=0;
            bool flag=0;
            for(int i=n;i<=15;++i)
                if(dfs(i,1)){
                    flag=1;
                    break;
                }
            if(!flag)puts("Impossible");
            continue;
        }
        if(sid<=6){
            f[0][1]=1e9;
            for(int i=1;i<=k;++i){
                f[i][0]=f[i][1]=1e9;
                for(int j=1;g[j]<=i;++j){
                    if(j>=n){
                        if(f[i-g[j]][0]+j+1<f[i][1])f[i][1]=f[i-g[j]][0]+j+1,pre[i][1]={j,0};
                    }else{
                        if(f[i-g[j]][0]+j+1<f[i][0])f[i][0]=f[i-g[j]][0]+j+1,pre[i][0]={j,0};
                    }
                    if(f[i-g[j]][1]+j+1<f[i][1])f[i][1]=f[i-g[j]][1]+j+1,pre[i][1]={j,1};
                }
                // cout<<"  "<<i<<' '<<f[i][0]<<' '<<f[i][1]<<','<<pre[i][0].first<<' '<<pre[i][0].second<<','<<pre[i][1].first<<' '<<pre[i][1].second<<endl;
            }
            if(f[k][1]==1e9)puts("Impossible");
            else{
                int m=0,p=k,now=1;
                while(p){
                    int c=pre[p][now].first,id=pre[p][now].second;
                    for(int i=0;i<c;++i)ans[++m]='0';
                    ans[++m]='1',p-=g[c],now=id;
                }
                for(int i=m-1;i;--i)putchar(ans[i]);
                puts("");
                continue;
            }
            continue;
        }
    }
    return 0;
}