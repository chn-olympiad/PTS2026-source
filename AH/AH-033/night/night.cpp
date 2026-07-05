#include<bits/stdc++.h>
#define OpenFile(x) freopen(#x".in","r",stdin),freopen(#x".out","w",stdout)
#define CloseFile fclose(stdin),fclose(stdout)
#define rep(x,y,z) for(register int x=(y);x<=(z);++x)
#define per(x,y,z) for(register int x=(y);x>=(z);--x)
#define getchar getchar_unlocked
#define N 255
using namespace std;
int get(int ans=0,int x=1){
    char ch=getchar();
    while(ch>'9'||ch<'0'){if(ch=='-')x=-1;ch=getchar();}
    while(ch<='9'&&ch>='0'){ans=(ans<<1)+(ans<<3)+ch-48;ch=getchar();}
    return ans*x;
}
int t,n,m,opt[N],pre[N],nxt[N],dir[N][N],a[N],b[N];
void init(){
    rep(i,1,n)dir[0][i]=-(dir[i][0]=(i%3==1)?1:((i%3==2)?-1:0));
    rep(i,1,n)
        rep(j,i,n)
            if(i>2)dir[j][i]=-(dir[i][j]=dir[i-2][j+1]);
            else dir[j][i]=-(dir[i][j]=dir[i-1][j-1]);
}
bool dfs(int l,int r,int rest,int L,int R,int id){
    if(!id||id>m)return false;
    if(!rest){
        rep(i,1,r-l-1)
            if(a[l+i]!=b[L+i-1])return false;
        return true;
    }
    bool ans=0;
    rep(i,0,n)
        rep(j,0,n){
            if(i+j>rest)break;
            if(dir[i][j])
                if((pre[l+i-1]^pre[l-1]^nxt[r-j+1]^nxt[r+1])==b[id]&&((id==R&&dir[i][j]==1)||(id==L&&dir[i][j]==-1))){
                    ans|=(dfs(l+i,r-j,rest-i-j,L-1,R,L-1)||dfs(l+i,r-j,rest-i-j,L,R+1,R+1));
                    if(ans)break;
                }
        }
    if(a[l]==b[id])
        ans|=(dfs(l+1,r,rest,L-1,R,L-1)||dfs(l+1,r,rest,L,R+1,R+1));
    if(a[r]==b[id])
        ans|=(dfs(l,r-1,rest,L-1,R,L-1)||dfs(l,r-1,rest,L,R+1,R+1));
    return ans;
}
void solve(){
    n=get(),m=get();
    rep(i,1,n)a[i]=get();
    rep(j,1,m)b[j]=get();
    init();
    nxt[n+1]=0;
    rep(i,1,n)pre[i]=pre[i-1]^a[i];
    per(i,n,1)nxt[i]=nxt[i+1]^a[i];
    bool ans=0;
    if(n<16)
        rep(i,1,m)
            ans=ans||dfs(1,n,n-m,i,i,i);
    else{
        int all=0;
        rep(j,1,m)all^=b[j];
        ans=(all==pre[n]);
    }
    puts(ans?"Yes":"No");
    if(ans){
        rep(i,1,n-m)printf("1 ");
        puts("");
    }
}
int main(){
    OpenFile(night);
    t=get(),t=get();
    rep(_,1,t)solve();
    return 0;
}
