#include<bits/stdc++.h> 
using namespace std;
long long dz[505][1005],anl[5005],anr[5005],wz,an,u,n,m,js,f,cnt,k,c,t;
string s;
//void dfs(int l,int r,int z){
//	if(z==k){
//		cout<<"Yes\n";
//		while(l--) cout<<anl[l+1];
//		cout<<s;
//		for(int i=1;i<=r;i++){
//			cout<<anr[i];
//		}
//		cout<<'\n';
//		js=1;
//		return ;
//	}
//	if(f==0){
//		anl[l+1]=0;
//		wz++;
//		cnt++;
//		dfs(l+1,r,z+r+n+l+1);
//		cnt--;
//		if(js) return ;
//		wz--;
//	}
//	else{
//		anl[l+1]=0;
//		cnt++;
//		dfs(l+1,r,z+n-1);
//		cnt--;
//		if(js) return ;
//	}
//	anr[r+1]=0;
//	int len=0;
//	dz[cnt+1][1]=1;
//	if(s[0]=='1') {
//		wz++;
//		dz[cnt+1][1]=0;
//	}
//	for(int i=1;i<n;i++){
//		dz[cnt+1][i+1]=1;
//		if(s[i]=='1') {
//			wz+=dz[cnt][i];
//			dz[cnt+1][i+1]=0;
//		}
//		len+=dz[cnt+1][i];
//	}
//	cnt++;
//	dfs(l,r+1,z+wz+len);
//	cnt--;len=0;
//	if(s[0]=='1') wz--;
//	for(int i=0;i<n;i++){
//		if(s[i]=='1') wz-=dz[cnt][i];
//	}
//	anr[r+1]=1;
//	dz[cnt+1][1]=1;
//	if(s[0]=='0') {
//		dz[cnt+1][1]=0;
//	}
//	for(int i=1;i<n;i++){
//		dz[cnt+1][i+1]=1;
//		if(s[i]=='0') {
//			dz[cnt+1][i+1]=0;
//		}
//		len+=dz[cnt+1][i];
//	}
//	cnt++;
//	dfs(l,r+1,z+wz+len);
//	cnt--;
//	if(js) return ;
//}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	if(c>=4&&c<=6){
		while(t--){
			cin>>n>>k>>s;
			k-=(n+1)*n/2-1;
			n--;
			if(k<0||n<0) {
				cout<<"Impossible\n";
				continue;
			}
			cout<<s;
			long long u=n;
			for(int i=0;k;){
				if(k>u){
					cout<<1;
					u=0;
				}
				k-=u;
				u=min(u+1,n);
			}
			cout<<'\n';
		}
	}
//	cin>>n>>k>>s;
//	for(int i=0;i<n;i++){
//		if(s[i]=='1') f=0;
//	}
//	for(int i=1;i<n;i++){
//		int j=i;
//		dz[0][n-i]=1;
//		for(;j<n;j++){
//			if(s[j]>s[j-i]){
//				dz[0][n-i]=0;
//				break;
//			}
//			if(s[j]<s[j-i]){
//				wz++;an+=n-j;
//				dz[0][n-i]=0;
//				break;
//			}
//		}
//	}
//	dfs(0,0,an);
//	if(js==0) cout<<"no";
	return 0;
}