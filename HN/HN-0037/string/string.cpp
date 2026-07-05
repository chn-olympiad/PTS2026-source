#include<bits/stdc++.h>
using namespace std;
const int maxn = 55;
const int maxk = 914;
//枚举最短串长度
bitset<maxk> dp[maxk][maxn][2];//dp[i][j][z] 处理到位置 i 当前 border 为 j 剩余的要求为 z 是否匹配到 n 过
array<int,4> DP[maxk][maxn][2][maxk];
int nxt[maxn];
char S[maxn];
int n,k;
string ans;
bool sol(int len){
    for(int i=0;i<=len+1;i++){
        for(int j=0;j<=n+1;j++){
            dp[i][j][0].reset();
            dp[i][j][1].reset();
        }
    }
    dp[0][0][0][k]=1;
    for(int i=1;i<=len;i++){
        for(int lst=0;lst<=n;lst++){
            for(int f=0;f<2;f++){
                for(int z=0;z<=k;z++){
                    for(int t='0';t<='1';t++){
                        //dp[i-1][lst][f][z]
                        if(dp[i-1][lst][f][z]==1){
                            int u=lst;
                            int Z=z;
                            //计算 i 位置的贡献
                            if(t<S[1]) Z-=(len-i+1);
                            while(u!=0){
                                //u -> nxt[u]
                                //u 的位置是 i-1-u+1 -> i-u
                                //产生永久的更小串
                                if(u<n&&t<S[u+1]){
                                    Z-=(len-(i-u)+1);
                                }else{
                                    //否则只有内部贡献（而且不能把等于 S 的贡献算上）
                                    //当然这里要求 border 已经失配（也就是会被算到贡献）
                                    if(u==n||S[u+1]!=t) Z-=min(u,n-1);
                                }
                                u=nxt[u];
                            }                                 
                            //新 border
                            u=lst;
                            while((u==n||S[u+1]!=t)&&u!=0) u=nxt[u];
                            if(S[u+1]==t) u++;
                            if(Z>=0){
                                dp[i][u][f|(u==n)][Z]=1;
                                DP[i][u][f|(u==n)][Z]={lst,f,z,t};
                            }
                        }                          
                    }
                }
            }
        }
    }
    for(int lst=0;lst<=n;lst++){
        for(int z=0;z<=k;z++){
            if(dp[len][lst][1][z]==1){
                //最后所有不为 n 的 border 有一次额外贡献
                int Z=z;
                int u=lst;
                while(u>0){
                    Z-=min(u,n-1);
                    u=nxt[u];
                }
                if(Z==0){
                    //构造答案
                    ans.clear();
                    array<int,3> now={lst,1,z};
                    for(int i=len;i>=1;i--){
                        ans+=DP[i][now[0]][now[1]][now[2]][3];
                        array<int,3> Now={DP[i][now[0]][now[1]][now[2]][0],DP[i][now[0]][now[1]][now[2]][1],DP[i][now[0]][now[1]][now[2]][2]};
                        swap(now,Now);
                    }
                    return true;
                }
            }
        }
    }
    return false;
}
const int lim = 900;
void work(){
    cin>>n>>k;
    nxt[0]=0;
    for(int i=1;i<=n;i++){
        cin>>S[i];
        if(i==1){
            nxt[1]=0;
        }else{
            int z=nxt[i-1];
            while(z>0&&S[z+1]!=S[i]) z=nxt[z];
            if(S[z+1]==S[i]) z++;
            nxt[i]=z;            
        }
    }
    //求解 nxt[1] - nxt[n]
    for(int i=n;i<=lim;i++){
        if(sol(i)==true){
            reverse(ans.begin(),ans.end());
            cout<<ans<<"\n";
            return ;
        }
    }
    cout<<"Impossible\n";
    return ;
}
bitset<maxn> g[4024][2026][2],G[4024][2026][2];
const int Lim = 4000;
void work1(){
    cin>>n>>k;
    for(int i=1;i<=n;i++) cin>>S[i];
    for(int i=0;i<=Lim+1;i++){
        for(int j=0;j<=k+1;j++){
            for(int z=0;z<=n+1;z++){
                for(int f=0;f<2;f++) g[i][j][f][z]=G[i][j][f][z]=0;
            }
        }
    }
    g[0][k][0][0]=1;
    bool flag=false;
    int up=0;
    for(int i=1;i<=Lim;i++){
        for(int j=k;j>=0;j--){
            for(int z=0;z<=n-1;z++){
                for(int f=0;f<2;f++){
                    if(g[i-1][j][f][z]==1){
                        //填 1
                        g[i][j][f][0]=1;
                        //填 0
                        if(j>=min(n-1,z+1)){                       
                            g[i][j-min(n-1,z+1)][f|(z+1==n)][min(z+1,n-1)]=1;
                        }
                    }
                }
            }
        }
        for(int z=0;z<=n-1;z++){
            if(g[i][0][1][z]==1){
                up=i;
                G[i][0][1][z]=1;
                flag=true;
                break;
            }
        }
        if(flag==true) break;
    }
    if(flag==true){
        //构造方案
        ans.clear();
        for(int i=up;i>=1;i--){
            bool l=false;
            for(int j=k;j>=0;j--){
                for(int z=0;z<=n-1;z++){
                    for(int f=0;f<2;f++){
                        if(g[i-1][j][f][z]==1){
                            //填 1
                            if(G[i][j][f][0]==1){
                                ans+='1';
                                G[i-1][j][f][z]=1;
                                l=true;
                                break;
                            }
                            //填 0
                            if(j>=min(n-1,z+1)){   
                                if(G[i][j-min(n-1,z+1)][f|(z+1==n)][min(z+1,n-1)]==1){
                                    ans+='0';
                                    G[i-1][j][f][z]=1;
                                    l=true;
                                    break;
                                }
                            }
                        }
                        if(l==true) break;
                    }
                    if(l==true) break;
                }
                if(l==true) break;
            }
        }
        reverse(ans.begin(),ans.end());
        cout<<ans<<"\n";
        return ;
    }
    cout<<"Impossible\n";
}
//S[i]=1 的话从后往前确定
void work2(){
    cin>>n>>k;
    for(int i=1;i<=n;i++) cin>>S[i];
    for(int i=0;i<=Lim+1;i++){
        for(int j=0;j<=k+1;j++){
            for(int z=0;z<=n+1;z++){
                for(int f=0;f<2;f++) g[i][j][f][z]=G[i][j][f][z]=0;
            }
        }
    }
    g[0][k][0][0]=1;
    bool flag=false;
    int up=0;
    for(int i=1;i<=Lim;i++){
        for(int j=k;j>=0;j--){
            for(int z=0;z<=n;z++){
                for(int f=0;f<2;f++){
                    if(g[i-1][j][f][z]==1){
                        //填 0
                        if(j>=i) g[i][j-i][f][0]=1;
                        //填 1
                        if(j>=((z+1<n)?i:n-1)){                       
                            g[i][j-((z+1<n)?i:n-1)][f|(z+1==n)][min(z+1,n)]=1;
                        }
                    }
                }
            }
        }
        for(int z=0;z<=n;z++){
            if(g[i][0][1][z]==1){
                up=i;
                G[i][0][1][z]=1;
                flag=true;
                break;
            }
        }
        if(flag==true) break;
    }
    if(flag==true){
        //构造方案
        ans.clear();
        for(int i=up;i>=1;i--){
            bool l=false;
            for(int j=k;j>=0;j--){
                for(int z=0;z<=n;z++){
                    for(int f=0;f<2;f++){
                        if(g[i-1][j][f][z]==1){
                            //填 0
                            if(j>=i&&G[i][j-i][f][0]==1){
                                G[i-1][j][f][z]=1;
                                ans+='0';
                                l=true;
                                break;
                            }
                            //填 1
                            if(j>=((z+1<n)?i:n-1)&&G[i][j-((z+1<n)?i:n-1)][f|(z+1==n)][min(z+1,n)]==1){                       
                                G[i-1][j][f][z]=1;
                                ans+='1';
                                l=true;
                                break;
                            }
                        }
                        if(l==true) break;
                    }
                    if(l==true) break;
                }
                if(l==true) break;
            }
        }
        cout<<ans<<"\n";
        return ;
    }
    cout<<"Impossible\n";
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int c,t;
    cin>>c>>t;
    if(c>=4&&c<=6){
        while(t--) work1();
    }else if(c>=7&&c<=9){
        while(t--) work2();   
    }else{
        while(t--) work();
    }
    return 0;
}