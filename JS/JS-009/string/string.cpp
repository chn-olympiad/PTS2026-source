#include<bits/stdc++.h>
using namespace std;
int n,k;
int to[12505][2];
int g[12505];
char s[205];
int id[205][205];
bitset<2005>f[2][2][12505],fb[70][2][12505],fc[70][2][12505];
void chkmn(int &x,int y){
    x=min(x,y);
}
int lcp(int l,int r,int p){
    int res=0;
    while(l+res<=r && p+res<=n && s[l+res]==s[p+res])res++;
    return res;
}
char chk[5005];
bool check(int len){
    // cerr<<"n="<<n<<endl;
    int qwq=0;
    for(int i=1;i<=len;i++){
        int res=0;
        while(i+res<=len && res+1<=n && chk[i+res]==s[res+1])res++;
        // cerr<<"res="<<res<<endl;
        if(res<n && (i+res>len || chk[i+res]<s[res+1]))qwq+=len-i+1;
        else if(res==n)qwq+=n-1;
        else qwq+=res;
        // cerr<<qwq<<endl;
    }
    // cerr<<qwq<<endl;
    return qwq==k;
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int cid,Tc;
    // return 0;
    scanf("%d%d",&cid,&Tc);
    while(Tc--){
        scanf("%d%d",&n,&k);
        int nm=0;
        for(int i=0;i<=n;i++)for(int j=i;j<=n;j++)if((i==0)==(j==0))id[i][j]=++nm;
        int B=sqrt(n+k/max(1,n-1));
        scanf("%s",s+1);
        if(n==1 && s[1]=='0'){
            printf("Impossible\n");
            continue;
        }
        int tot=0;
        for(int i=1;i<=n;i++){
            int res=lcp(i,n,1);
            if(i+res<=n && s[i+res]<s[1+res])tot+=n-i+1;
            else tot+=res;
        }
        if(tot>k){
            printf("Impossible\n");
            continue;
        }
        to[1][s[1]-'0']=id[1][1];
        to[1][(s[1]-'0')^1]=id[0][0];
        for(int i=1;i<=n;i++)if(s[i]!=s[1])to[1][(s[1]-'0')^1]=id[i][i];
        for(int i=1;i<=n;i++)for(int j=i;j<=n;j++){
            for(int c=0;c<=1;c++){
                int len=0;
                to[id[i][j]][c]=1;
                for(int k=1;k<=n;k++){
                    if(s[k]!=c+'0')continue;
                    int res=1+lcp(i,j,k+1);
                    if(res>len){
                        len=res;
                        to[id[i][j]][c]=id[k][k+len-1];
                    }
                }
            }
        }
        g[1]=0;
        for(int i=1;i<=n;i++)for(int j=i;j<=n;j++)g[id[i][j]]=lcp(i,j,1);
        memset(f,0,sizeof(f));
        f[0][0][1][0]=1;
        int cur=0,lst=1;
        int ans=0;
        int cp,cv=1,cs=k;
        while(1){
            // cerr<<ans<<endl;
            if(ans%B==0){
                for(int v=0;v<=1;v++)for(int i=0;i<=nm;i++)fb[ans/B][v][i]=f[cur][v][i];
            }
            ans++;
            swap(cur,lst);
            for(int i=0;i<=nm;i++){
                f[cur][0][i].reset();
                f[cur][1][i].reset();
            }
            for(int v=0;v<=1;v++)for(int i=0;i<=nm;i++){
                if(f[lst][v][i].any())for(int c=0;c<=1;c++){
                    int pr=to[i][c];
                    int d=g[pr];
                    if(d<n && (d==ans || s[d+1]=='1'))d=ans;
                    else if(d==n)d=n-1;
                    // printf("trans [%d,%d] -> [%d,%d] d=%d c=%d\n",i,j,pr.first,pr.second,d,c);
                    f[cur][v][pr]|=f[lst][v][i]<<d;
                }
            }
            f[cur][1][id[1][n]]|=f[cur][0][id[1][n]];
            int fl=0;
            for(int i=0;i<=nm;i++){
                if(f[cur][1][i][k]){
                    cp=i;
                    fl=1;
                }
                // for(int l=0;l<=k;l++){
                //     if(f[cur][0][i][j][l])printf("%d %d %d %d %d\n",ans,0,i,j,l);
                //     if(f[cur][1][i][j][l])printf("%d %d %d %d %d\n",ans,1,i,j,l);
                // }
            }
            if(fl)break;
        }
        // printf("%d %d %d %d\n",cl,cr,cs,cv);
        if(f[cur][0][cp][k])cv=0;
        // cerr<<"qwq"<<endl;
        // cerr<<"B="<<B<<endl;
        // printf("%d\n",ans);
        int ccf=0;
        for(int r=(ans-1)/B;r>=0;r--){
            // cerr<<r<<endl;
            for(int v=0;v<=1;v++)for(int i=0;i<=nm;i++)fc[0][v][i]=fb[r][v][i];
            // cerr<<"r="<<r<<endl;
            // printf("r=%d\n",r);
            int lim=min(ans-r*B,B);
            // cerr<<"lim="<<lim<<endl;
            for(int t=1;t<lim;t++){
                // cerr<<t<<endl;
                for(int i=0;i<=nm;i++){
                    fc[t][0][i].reset();
                    fc[t][1][i].reset();
                }
                for(int v=0;v<=1;v++)for(int i=0;i<=nm;i++){
                    if(fc[t-1][v][i].any())for(int c=0;c<=1;c++){
                        auto pr=to[i][c];
                        int d=g[pr];
                        if(d<n && (d==r*B+t || s[d+1]=='1'))d=r*B+t;
                        else if(d==n)d=n-1;
                        fc[t][v][pr]|=fc[t-1][v][i]<<d;
                    }
                }
                fc[t][1][id[1][n]]|=fc[t][0][id[1][n]];
            }
            for(int t=lim-1;t>=0;t--){
                // printf("pos=%d\n",r*B+t);
                int fl=0;
                for(int v=0;v<=1;v++)for(int i=0;i<=nm;i++){
                    if(fl)break;
                    if(fc[t][v][i].any())for(int c=0;c<=1;c++){
                        // printf("i=%d, j=%d\n",i,j);
                        auto pr=to[i][c];
                        int d=g[pr];
                        if(d<n && (d==r*B+t+1 || s[d+1]=='1'))d=r*B+t+1;
                        else if(d==n)d=n-1;
                        // printf("%d %d %d\n",pr.first,pr.second,d);
                        // printf("*%d\n",(int)fc[t][0][3][4][3]);
                        if(pr==cp && v==cv && cs>=d && fc[t][v][i][cs-d]){
                            cp=i,cs-=d;
                            fl=1;
                            chk[++ccf]=c+'0';
                            printf("%d",c);
                            // printf("c=%d\n",c);
                            // printf("cl=%d, cr=%d, cs=%d, cv=%d\n",cl,cr,cs,cv);
                            break;
                        }
                    }
                }
                if(cp==id[1][n] && cv==1 && fc[t][0][id[1][n]][cs])cv=0;
            }
        }
        printf("\n");
        assert(ans==ccf && check(ans));
    }
    return 0;
}