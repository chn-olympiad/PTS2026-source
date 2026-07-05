#include <bits/stdc++.h>
using namespace std;
int sid,T,n,m,st[20],ans,an[20],a[210],f[2010],g[210],dp[2010],dd[2010][71][51][2],mx,now,v1,v2,v3;
string s;
inline int ck(int q){
	if(q>=ans){
		return 1;
	}
	int sum=0,op=0;
	for(int i=1;i<=q;i++){
		int flag=1,fl=0;
		for(int j=1;j<n&&i+j-1<=q;j++){
			if(!fl&&st[i+j-1]>a[j]){
				flag=0;
				break;
			}
			if(st[i+j-1]<a[j]){
				fl=1;
			}
			sum++;
		}
		if(!flag||i+n-1>q){
			continue;
		}
		if(fl||st[i+n-1]<a[n]){
			sum+=q-(i+n-2);
		}
		if(!fl&&st[i+n-1]==a[n]){
			op=1;
		}
	}
	if(sum!=m||!op){
		return 0;
	}
	ans=q;
	for(int i=1;i<=ans;i++){
		an[i]=st[i];
	}
	return 1;
}
inline void dfs(int q){
	if(q>15){
		return;
	}
	if(ck(q)){
		return;
	}
	q++;
	st[q]=0;
	dfs(q);
	st[q]=1;
	dfs(q);
	return;
}
inline void D(int q){
	if(!q){
		return;
	}
	if(dp[q]*(n-1)==q){
		for(int i=1;i<=dp[q];i++){
			cout<<0;
		}
		return;
	}
	for(int i=1;i<=m;i++){
		if(dp[q]==dp[q-f[i]]+i+1){
			D(q-f[i]);
			cout<<1;
			for(int j=1;j<=i;j++){
				cout<<0;
			}
			break;
		}
	}
	return;
}
inline void de(int i,int j,int k,int op){
	if(!i){
		return;
	}
	if(k){
		if(k!=n){
			de(i-j,j-1,k-1,op);
		}
		else{
			if(dd[i][j][k][op]==dd[i-j][j][k][op]+1){
				de(i-j,j,k,op);
			}
			else if(dd[i][j][k][op]==dd[i-j][j][k-1][op]+1){
				de(i-j,j,k-1,op);
			}
			else{
				de(i-j,j,k-1,0);
			}
		}
		cout<<1;
	}
	else{
		for(int lt=0;lt<=n;lt++){
			if(dd[i][j][k][op]==dd[i-j][j-1][lt][op]+1){
				de(i-j,j-1,lt,op);
				cout<<0;
				return;
			}
		}
	}
	return;
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>sid>>T;
	while(T--){
		cin>>n>>m;
		cin>>s;
		for(int i=1;i<=n;i++){
			a[i]=s[i-1]-'0';
		}
		ans=1e9;
		if(sid<=3){
			dfs(0);
			if(ans<=15){
				for(int i=1;i<=ans;i++){
					cout<<an[i];
				}
				cout<<'\n';
			}
			else{
				cout<<"Impossible\n";
			}
			continue;
		}
		if(sid<=6){
			for(int i=1;i<n;i++){
				f[i]=f[i-1]+i;
			}
			for(int i=n;i<=m;i++){
				f[i]=f[i-1]+n-1;
			}
			if(f[n]>m){
				cout<<"Impossible\n";
				continue;
			}
			if(n==1&&m){
				cout<<"Impossible\n";
				continue;
			}
			m-=f[n];
			for(int i=1;i<=m;i++){
				dp[i]=1e9;
			}
			for(int i=1;i<=m/(n-1);i++){
				dp[i*(n-1)]=i;
			}
			dp[0]=0;
			for(int i=1;i<=m;i++){
				for(int j=1;j<=m;j++){
					if(i<f[j]){
						break;
					}
					dp[i]=min(dp[i],dp[i-f[j]]+j+1);
				}
			}
			if(dp[m]==1e9){
				cout<<"Impossible\n";
				continue;
			}
			else{
				for(int i=1;i<=n;i++){
					cout<<0;
				}
				D(m);
				cout<<'\n';
				continue;
			}
			continue;
		}
		if(sid<=9){
			while(now<m){
				mx++;
				now+=mx;
			}
			for(int i=0;i<=m;i++){
				for(int j=0;j<=mx;j++){
					for(int k=0;k<=n;k++){
						dd[i][j][k][0]=dd[i][j][k][1]=1e9;
					}
				}
			}
			dd[0][0][0][0]=0;
			for(int i=0;i<=m;i++){
				for(int j=0;j<=mx;j++){
					if(i>=j){
						if(j){
							for(int k=0;k<=n;k++){
								dd[i][j][0][0]=min(dd[i][j][0][0],dd[i-j][j-1][k][0]+1);
								dd[i][j][0][1]=min(dd[i][j][0][1],dd[i-j][j-1][k][1]+1);
							}
							for(int k=1;k<n;k++){
								dd[i][j][k][0]=min(dd[i][j][k][0],dd[i-j][j-1][k-1][0]+1);
								dd[i][j][k][1]=min(dd[i][j][k][1],dd[i-j][j-1][k-1][1]+1);
							}
						}
						dd[i][j][n][1]=min(dd[i][j][n][1],dd[i-j][j][n-1][0]+1);
						dd[i][j][n][1]=min(dd[i][j][n][1],dd[i-j][j][n-1][1]+1);
						dd[i][j][n][1]=min(dd[i][j][n][1],dd[i-j][j][n][1]+1);
					}
				}
			}
			ans=1e9;
			for(int j=0;j<=mx;j++){
				for(int k=0;k<=n;k++){
					if(dd[m][j][k][1]<ans){
						ans=dd[m][j][k][1];
						v1=m,v2=j,v3=k;
					}
				}
			}
			if(ans==1e9){
				cout<<"Impossible\n";
				continue;
			}
			de(v1,v2,v3,1);
			cout<<'\n';
			continue;
		}
	}
	return 0;
}
