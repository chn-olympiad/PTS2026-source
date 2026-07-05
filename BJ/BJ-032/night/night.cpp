#include<iostream>
#include<vector>
#include<cmath>
#include<algorithm>
#include<cstring>
using namespace std;
const int maxn=255;
const int to[4][2]={{1,0},{1,2},{-1,2},{3,3}};
int cid,TT,n,m,a[maxn],b[maxn],pb[maxn],pre[maxn],dp1[maxn][4],dp2[maxn][4];
pair<int,int> zf1[maxn][4],zf2[maxn][4];
int lt[maxn],ct;
vector<int> vc[maxn][3];
void init(){
    ct=0;
    for(int i=1;i<=n;++i)lt[++ct]=pre[i];
    sort(lt+1,lt+ct+1);
    ct=unique(lt+1,lt+ct+1)-lt-1;
    for(int i=1;i<=ct;++i)for(int j=0;j<=2;++j){
        vc[i][j].clear();
        vc[i][j].push_back(0);
    }
    for(int i=1;i<=n;++i){
        vc[lower_bound(lt+1,lt+ct+1,pre[i])-lt][i%3].push_back(i);
    }
    for(int i=1;i<=ct;++i)for(int j=0;j<=2;++j)vc[i][j].push_back(n+1);
}
int query1(int l,int t,int x){
    int g=lower_bound(lt+1,lt+ct+1,x)-lt;
    if(g>ct||lt[g]!=x)return n+1;
    t%=3;
    return *lower_bound(vc[g][t].begin(),vc[g][t].end(),l);
}
int query2(int r,int t,int x){
    int g=lower_bound(lt+1,lt+ct+1,x)-lt;
    if(g>ct||lt[g]!=x)return 0;
    t%=3;
    return *(upper_bound(vc[g][t].begin(),vc[g][t].end(),r)-1);
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(false);cin.tie(0);
    cin>>cid>>TT;
    while(TT--){
        cin>>n>>m;
        int ss=0;
        for(int i=1;i<=n;++i)cin>>a[i],ss^=a[i];
        for(int i=1;i<=m;++i)cin>>b[i],ss^=b[i];
        if(ss){cout<<"No\n";continue;}
        int flg=0;
        for(int i=1;i<=m;++i)pb[i]=pb[i-1]^b[i];
        for(int T=1;T<=n;++T){
            pre[T]=a[T];pre[T-1]=a[T-1];
            for(int i=T+1;i<=n;++i)pre[i]=pre[i-1]^a[i];
            for(int i=T-2;i>=1;--i)pre[i]=pre[i+1]^a[i];
            init();
            dp1[0][0]=dp1[0][1]=dp1[0][2]=dp1[0][3]=T-1;
            for(int i=0,sc=0;i<m;++i){
                int x=b[i+1];sc^=x;
                for(int j=0;j<=3;++j)dp1[i+1][j]=n+1;
                for(int j=0;j<=3;++j)if(dp1[i][j]<n){
                    int nx[2]={n+1,n+1};
                    if(a[dp1[i][j]+1]==x&&j<3)nx[0]=dp1[i][j]+1;
                    nx[1]=query1(dp1[i][j]+2,dp1[i][j]+(j==3?2:1),sc);
                    for(int u=0;u<=1;++u)if(nx[u]<=n&&to[j][u]!=-1){
                        if(dp1[i+1][to[j][u]]>nx[u]){
                            dp1[i+1][to[j][u]]=nx[u];
                            zf1[i+1][to[j][u]]=make_pair(i,j);
                        }
                    }
                }
            }
            dp2[m+1][0]=dp2[m+1][1]=dp2[m+1][2]=dp2[m+1][3]=T;
            for(int i=m+1,sc=0;i>=2;--i){
                int x=b[i-1];sc^=x;
                for(int j=0;j<=3;++j)dp2[i-1][j]=0;
                for(int j=0;j<=3;++j)if(dp2[i][j]>1){
                    int nx[2]={0,0};
                    if(a[dp2[i][j]-1]==x&&j<3)nx[0]=dp2[i][j]-1;
                    nx[1]=query2(dp2[i][j]-2,dp2[i][j]-(j==3?2:1),sc);
                    //if(TT==3&&T==2&&i==m+1&&j==0)printf("d %d\n",nx[0]);
                    for(int u=0;u<=1;++u)if(nx[u]&&to[j][u]!=-1){
                        if(dp2[i-1][to[j][u]]<nx[u]){
                            dp2[i-1][to[j][u]]=nx[u];
                            zf2[i-1][to[j][u]]=make_pair(i,j);
                        }
                    }
                    //if(T==7)printf("%d %d %d\n",i,j,dp2[i][j]);
                }
            }
            for(int i=0;i<=m;++i){
                dp1[i][2]=min(dp1[i][2],dp1[i][0]);
                dp1[i][2]=min(dp1[i][2],dp1[i][1]);
            }
            for(int i=1;i<=m+1;++i){
                dp2[i][2]=max(dp2[i][2],dp2[i][0]);
                dp2[i][2]=max(dp2[i][2],dp2[i][1]);
            }
            for(int i=0;i<=m;++i){
                //if(TT==3&&T==2&&i==1)printf("d %d %d\n",dp1[i][3],dp2[i+1][1]);
                if((n-T+1)%3==i%3&&(T-1)%3==2*(m-i)%3&&pre[n]==pb[i]){
                    if(dp1[i][2]<=n&&dp2[i+1][3]>=1){
                        cout<<"Yes\n";
                        flg=1;break;
                    }
                }
                if((n-T+1)%3==2*i%3&&(T-1)%3==(m-i)%3&&pre[n]==pb[i]){
                    if(dp1[i][3]<=n&&dp2[i+1][2]>=1){
                        cout<<"Yes\n";
                        flg=1;break;
                    }
                }
            }
            if(flg)break;
            for(int i=1;i<=m;++i){
                if(((n-T+1-(i-1))-(T-1-2*(m-i))-1)%3==0){
                    if(dp1[i-1][2]<n&&dp2[i+1][3]>1){
                        //printf("%d %d\n",dp2[2][3],dp2[3][3]);
                        cout<<"Yes\n";
                        flg=1;break;
                    }
                }
                //if(T==4&&i==2)printf("%d\n",dp2[i+1][3]);
                if(((n-T+1-2*(i-1))-(T-1-(m-i))+1)%3==0){
                    if(dp1[i-1][3]<n&&dp2[i+1][2]>1){
                        cout<<"Yes\n";
                        flg=1;break;
                    }
                }
            }
            if(flg)break;
        }
        if(!flg)cout<<"No\n";
        else{for(int i=1;i<=n-m;++i)cout<<"1 ";cout<<'\n';}
    }
    return 0;
}