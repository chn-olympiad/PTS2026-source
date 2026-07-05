#include<bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int,int>
#define F first
#define S second
#define mkp make_pair
#define bug cout<<"---\n";
const int inf=1e15;
int c,T;
int n,K;
string s;
int A[22],B[22],C[22],D[22];
int usg[22],utt,a[22];
int Aok(int x,int len){
	utt=0;
	for(int i=1;i<=len;i++){
		usg[i]=x%2;
		x>>=1;
	}
	int fff=0;
	for(int l=1;l+n-1<=len;l++){
		int r=l+n-1,flag=0;
		for(int k=l;k<=r;k++){
			if(usg[k]!=a[k-l+1]){
				flag=1;
				break;
			}
		}
		if(flag==0) fff=1;
	}
	if(fff==0) return 0;
//	for(int i=1;i<=len;i++) cout<<usg[i];
//	cout<<"---\n"; 
	int cnt=0;
	for(int l=1;l<=len;l++){
		for(int r=l;r<=len;r++){
			int flag=1;
			for(int k=l;k<=r;k++){
				if(k-l+1>n){
					flag=0;
					break;
				}else if(usg[k]<a[k-l+1]) break;
				else if(usg[k]>a[k-l+1]){
					flag=0;
					break;
				}
				if(k-l+1==n){
					flag=0;
					break;
				} 
			}
			
			cnt+=flag;
		} 
	}
	return cnt==K;
}
int lg2(int x){
	if(x==0) return 0;
	return log2(x);
}
int f[2010],dp[2010],fr[2010];
int vis[2010][2010],frc[2010][2010];
queue<pii >q;
signed main(){
	C[0]=1;
	A[1]=A[2]=A[3]=1;
	B[4]=B[5]=B[6]=1;
	C[7]=C[8]=C[9]=1;
	D[10]=D[11]=D[12]=1;
//	ios::sync_with_stdio(0);cin.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>T;
	while(T--){
		cin>>n>>K>>s;
		for(int i=0;i<n;i++) a[i+1]=s[i]-'0';
		if(A[c]){
			int Sit=32767,flag=-1,flen=0;
			for(int len=n;len<=15;len++){
				for(int res=0;res<=Sit;res++){
					if(lg2(res)>len) break;
					if(Aok(res,len)){
						flag=res;
						flen=len;
						break;
					}
				}if(flag!=-1) break;
			}
				
			if(flag==-1) cout<<"Impossible\n";
			else{
				for(int i=1;i<=flen;i++){
					cout<<flag%2;
					flag>>=1; 
				}cout<<"\n";
			}
//			cout<<"---"<<Aok(5,4)<<"---\n";
		}if(B[c]){
			if(n==1){
				cout<<"Impossible\n";
				continue;
			}
			f[1]=1;
			for(int i=2;i<=2010;i++){
				f[i]=f[i-1]+min(i,n-1);
				dp[i]=inf;
				fr[i]=0;
			}
			dp[1]=inf;
			fr[1]=0;
			for(int i=n;f[i]<=K;i++){
				dp[f[i]]=i;
				fr[f[i]]=0;
			}
			for(int i=1;f[i]<=K;i++){
				for(int j=max(f[i],f[n]);j<=K;j++){
					int xx=dp[j-f[i]]+i+1,xxfr=j-f[i];
					if(xx<dp[j]){
						dp[j]=xx;
						fr[j]=xxfr;
					}
				}
			}
			if(dp[K]==inf) cout<<"Impossible\n";
			else{
				int p=K;
				while(p){
					if(fr[p]){
						int len=dp[p]-dp[fr[p]]-1;
						for(int i=1;i<=len;i++) cout<<0;
						cout<<1;
					}else{
						int len=dp[p]-dp[fr[p]];
						for(int i=1;i<=len;i++) cout<<0;
					}p=fr[p];
				}cout<<"\n";
			}
		}if(C[c]){
			for(int i=0;i<=K;i++) for(int j=0;j<=K;j++) vis[i][j]=0;
			f[1]=1;
			if(n==1) f[1]=0;
			for(int i=2;i<=2010;i++){
				f[i]=f[i-1]+min(i,n-1);
			}
			for(int i=n;f[i]<=K&&i<=K;i++){
				q.push(mkp(i,f[i]));
				vis[i][f[i]]=1;
				frc[i][f[i]]=0;
			}
			int minn=inf;
			while(!q.empty()){
				int i=q.front().F,j=q.front().S;q.pop();
				if(j==K) minn=min(minn,i);
				if(i>=minn) continue;
//				
				if(vis[i+1][j+i+1]==0&&j+i+1<=K){
					vis[i+1][j+i+1]=1;
					frc[i+1][j+i+1]=1;
					q.push(mkp(i+1,j+i+1));
				}
				for(int k=1;j+f[k]<=K&&i+k<=K;k++){
//				cout<<k<<" "<<K<<"---\n";
					if(f[k]==0&&k==2) break;
					int pi=i+k,pj=j+f[k];
					if(vis[pi][pj]) continue;
					vis[pi][pj]=1;
					frc[pi][pj]=k*2;
					q.push(mkp(pi,pj));
				}
			}
			int flag=0;
			for(int i=1;i<=K;i++){
				if(vis[i][K]){
					flag=i;
					break;
				}
			}
			if(flag==0) cout<<"Impossible\n";
			else{
				int i=flag,j=K;
				while(1){
//				printf("%d %d ---\n",i,j);
					if(frc[i][j]){
						if(frc[i][j]%2==1){
							cout<<0;
							j-=i;
							i--;
						}else{
							int len=frc[i][j]/2;
							for(int miao=1;miao<=len;miao++) cout<<1;
							j-=f[len];
							i-=len;
						}
					}else{
						for(int miao=1;miao<=i;miao++) cout<<1;
						break;
					}
				}cout<<"\n";
			}
//			bug
		}
	}


	return 0;
}

