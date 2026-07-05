#include<bitset>
#include<cstdio>
#include<vector>
#include<cstring>
#include<iostream>
#include<algorithm>
#define fi first
#define se second
using namespace std;
typedef long long LL;
typedef pair<int,int> PII;
const int N=205,M=205*3005*2;
int n,k,a[N]; char s[N];
int tr[N*N][2],fa[N*N],idx; bool vld[N*N];
bitset<3009> bs[M][2];
int g[N*N][2],gg[N*N];
PII sft[N*N],cnt[N*N];
void ins(int l){
    int p=1;
    vld[p]=1;
    for(int i=l;i<=n;i++){
        int u=s[i]-'0';
        if(!tr[p][u]) tr[p][u]=++idx;
        p=tr[p][u];
        vld[p]=1;
    }
}
int f(PII a,int b){
    return min(a.fi*b+a.se,3001);
}
void solve(){
    memset(tr,0,sizeof(tr)); idx=1;
    memset(vld,0,sizeof(vld));
    scanf("%d%d%s",&n,&k,s+1);
    for(int i=1;i<=n;i++) ins(i);
    for(int i=1,ed=idx;i<=ed;i++){
        if(!tr[i][0]){
            tr[i][0]=++idx;
            if(!tr[i][1]) tr[i][1]=idx;
        }
        else if(!tr[i][1]) tr[i][1]=++idx;
        fa[tr[i][0]]=fa[tr[i][1]]=i;
    }
    // for(int i=1;i<=idx;i++) printf("tr %d %d %d\n",i,tr[i][0],tr[i][1]);
    for(int i=1;i<=idx;i++){
        int p=i,l=0;
        while(p^1) a[++l]=tr[fa[p]][0]==p?0:1,p=fa[p];
        reverse(a+1,a+1+l);
        sft[i]={0,0};
        for(int p=1;p<=l&&p<=n;p++){
            if(a[p]<s[p]-'0'){
                sft[i]={1,0};
                break;
            }
            else if(a[p]>s[p]-'0'){
                sft[i].se=p-1;
                break;
            }
            if(p==n){
                sft[i].se=n-1;
                break;
            }
            if(p==l){
                sft[i].se=l;
                break;
            }
        }
        for(int o:{0,1}){
            a[0]=o;
            int p=1;
            for(int i=0;i<=l;i++) if(tr[p][a[i]]) p=tr[p][a[i]];
            g[i][o]=p;
        }
        // printf("%d g %d %d sft %d %d\n",i,g[i][0],g[i][1],sft[i].fi,sft[i].se);
    }
    for(int i=1;i<=idx;i++){
        int p=i;
        cnt[i]={0,0};
        for(int j=n;j;j--) p=g[p][s[j]-'0'],cnt[i].fi+=sft[p].fi,cnt[i].se+=sft[p].se+sft[p].fi*(n-j+1);
        gg[i]=p;
        // printf("%d gg %d %d %d\n",i,gg[i],cnt[i].fi,cnt[i].se);
    }
    if(cnt[1].se>k) return puts("Impossible"),void();
    if(cnt[1].se==k) return printf("%s\n",s+1),void();
    int rd=0,cur=0;
    bs[1][0].set(0);
    bs[gg[1]][1].set(cnt[1].se);
    for(rd++;idx*(rd+1)<M;rd++){
        for(int u=1;u<=idx;u++){
            for(int o:{0,1}) for(int c:{0,1}){
                bs[rd*idx+g[u][c]][o]|=bs[(rd-1)*idx+u][o]<<f(sft[g[u][c]],rd+o*n);
            }
            for(int c:{0,1}) bs[rd*idx+gg[g[u][c]]][1]|=bs[(rd-1)*idx+u][0]<<f(sft[g[u][c]],rd)+f(cnt[g[u][c]],rd);
        }
        // continue;
        // for(int u=1;u<=idx;u++) for(int o:{0,1}) for(int i=0;i<=k;i++) if(bs[rd*idx+u][o].test(i)) printf("%d %d %d %d\n",rd,u,o,i);
        for(int u=1;u<=idx;u++) if(bs[rd*idx+u][1].test(k)){
            cur=u;
            break;
        }
        if(cur) break;
    }
    // return;
    // printf("rd=%d\n",rd);
    int tmp_rd=rd;
    if(!cur) puts("Impossible");
    else{
        vector<int> res;
        int p=k,o=1;
        while(rd){
            // printf("%d %d %d\n",rd,p,res.size());
            bool flg=0;
            for(int u=1;u<=idx&&!flg;u++){
                for(int c:{0,1}){
                    int del=f(sft[g[u][c]],rd+o*n);
                    if(g[u][c]==cur&&p>=del&&bs[(rd-1)*idx+u][o].test(p-del)){
                        res.push_back(c);
                        p-=del;
                        cur=u;
                        flg=1;
                        break;
                    }
                }
                if(o&&!flg){
                    for(int c:{0,1}){
                        int del=f(sft[g[u][c]],rd)+f(cnt[g[u][c]],rd);
                        if(gg[g[u][c]]==cur&&p>=del&&bs[(rd-1)*idx+u][0].test(p-del)){
                            // printf("--gg %d %d %d\n",u,c,n);
                            for(int i=1;i<=n;i++) res.push_back(s[i]-'0');
                            res.push_back(c);
                            // printf("sz %d\n",res.size());
                            p-=del;
                            cur=u;
                            o=0;
                            flg=1;
                            break;
                        }
                    }
                }
            }
            rd--;
        }
        // printf("o %d\n",o);
        if(o) for(int i=1;i<=n;i++) res.push_back(s[i]-'0');
        for(int &x:res) printf("%d",x); puts("");
    }
    for(int i=0;i<M&&i<=idx*(tmp_rd+1);i++) bs[i][0].reset(),bs[i][1].reset();
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int SJQ,T; scanf("%d%d",&SJQ,&T);
    while(T--) solve();
    return 0;
}