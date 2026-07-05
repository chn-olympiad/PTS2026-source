#include<bits/stdc++.h>
using namespace std;
#define int long long
const int maxn=1505,mod=998244353;
int power(int a,int b){
    int res=1;
    while(b){
        if(b&1) res*=a,res%=mod;
        a*=a,a%=mod,b>>=1;
    }
    return res;
}
int c,t,n,sz[maxn],dp[maxn][maxn],len[maxn],ans,p[maxn][maxn];
int p3[maxn][maxn],p2[maxn][maxn],inv[100000],s[maxn];
vector<int>v[maxn];
void dfs(int x,int fa){
    sz[x]=1,len[x]=1;
    if(fa!=-1&&v[x].size()==1||!v[x].size()){
		dp[x][1]=1;
		return;
	}
    int lst=0,sum=0;
    for(int i=0;i<v[x].size();i++){
        int y=v[x][i];
        if(y==fa) continue;
        dfs(y,x);
        sz[x]+=sz[y];
        len[x]=max(len[x],len[y]+1);
	}
	if(sz[x]==len[x]){
		dp[x][len[x]]=1;
		return;
	}
	for(int i=0;i<v[x].size();i++){
		int y=v[x][i];
		if(y==fa) continue;
        for(int j=1;j<=len[y];j++)
            for(int k=j;k<=j+sum;k++){
                p[y][k]=(p[y][k]+p[lst][k-j]*dp[y][j])%mod;
//                cout<<p[y][k]<<"   ";
			}
//		cout<<y<<endl;
        lst=y,sum+=len[y];
    }
    lst=sum=0;
    for(int i=v[x].size()-1;i>=0;i--){
        int y=v[x][i];
        if(y==fa) continue;
        for(int j=1;j<=len[y];j++)
            for(int k=j;k<=sum+j;k++){
                p2[y][k]=(p2[y][k]+p2[lst][k-j]*dp[y][j])%mod;
//                cout<<p2[y][k]<<"  ";
			}
        s[y]=s[lst]+len[y];
        lst=y,sum+=len[y];
 //       cout<<y<<endl;
    }
    int ss=sum;
    v[x].push_back(0);
    lst=sum=0;
    for(int i=0;i<v[x].size();i++){
        int y=v[x][i];
        if(y==fa) continue;
        int nxt;
        if(i<v[x].size()-1){
            nxt=v[x][i+1];
            if(nxt==fa&&i<v[x].size()-2) nxt=v[x][i+2];
            else if(nxt==fa) nxt=0;
        }
        else nxt=0;
        for(int j=0;j<=sum;j++)
            for(int k=j;k<=s[nxt]+j;k++)
                p3[y][k]=(p3[y][k]+p2[nxt][k-j]*p[lst][j])%mod;
        for(int j=1;j<=len[y];j++){
            for(int k=0;k<=ss;k++)
                ans=(ans+(sz[x]-sz[y]-1)*p3[y][k]%mod*dp[y][j]%mod*j%mod*inv[j+k]%mod)%mod,dp[x][j+1]+=p3[y][k]*dp[y][j]%mod*j%mod*inv[j+k]%mod,dp[x][j+1]%=mod;
        }
//        for(int k=1;k<=ss;k++){
//			cout<<p3[y][k]<<"    ";
//		}
//		cout<<y<<endl;
        sum+=len[y],lst=y;
    }
}
signed main(){
    freopen("recollect.in","r",stdin);
    freopen("recollect.out","w",stdout);
    cin>>c>>t;
    for(int i=1;i<100000;i++) inv[i]=power(i,mod-2);
    while(t--){
		ans=0;
        cin>>n;
        for(int i=1;i<=n;i++) v[i].clear();
        for(int i=1;i<=n;i++)
			for(int j=0;j<=n;j++)
				p[i][j]=p2[i][j]=p3[i][j]=dp[i][j]=0;
        p[0][0]=1;
        p2[0][0]=1;
        for(int i=1;i<n;i++){
            int x,y;
            cin>>x>>y;
            v[x].push_back(y);
            v[y].push_back(x);
        }
        dfs(1,-1);
        cout<<ans<<endl;
    }
}
/*
0 2
8
1 2
1 3
2 4 
2 5
2 6
5 7
3 8
5
1 2
1 3
2 4
2 5
*/
