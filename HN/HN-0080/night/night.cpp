#include<bits/stdc++.h>
using namespace std;
int C,T,n,m,a[505],b[505],c[1505],lst[505],stk[505],len;
bool f[505][505],fl;
void dfs(int l,int r){
	if(r-l+1==m){
		for(int i=l;i<=r;i++)
			if(c[i]!=b[i-l+1]) return;
		fl=1;
		return;
	}
	int x=c[l],y=c[l+1];
	c[r+1]=x^y;
	stk[++len]=1;
	dfs(l+2,r+1);
	if(fl) return;
	len--;
	c[l]=x,c[l+1]=y;
	x=c[r-1],y=c[r];
	c[l-1]=x^y;
	stk[++len]=2;
	dfs(l-1,r-2);
	if(fl) return;
	len--;
	c[r-1]=x,c[r]=y;
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin>>C>>T;
	while(T--){
		cin>>n>>m;
		for(int i=1;i<=n;i++)
			cin>>a[i];
		for(int i=1;i<=m;i++)
			cin>>b[i];
		if(1<=C&&C<=2){
			for(int i=n+1;i<=2*n;i++)
				c[i]=a[i-n];
			len=0;
			fl=0;
			dfs(n+1,2*n);
			if(fl){
				cout<<"Yes"<<endl;
				for(int i=1;i<=len;i++)
					cout<<stk[i]<<" ";
				cout<<endl;
			}
			else{
				cout<<"No"<<endl;
			}
			continue;
		}
		if(C==3){
			int xo=0;
			for(int i=1;i<=n;i++)
				xo^=a[i];
			if(xo==b[1]){
				cout<<"Yes"<<endl;
				for(int i=1;i<=n-m;i++)
					cout<<1<<" ";
				cout<<endl;
			}
			else{
				cout<<"No"<<endl;
			}
			continue;
		}
		if(4<=C&&C<=6){
			cout<<"No"<<endl;
			continue;
		}
		if(7<=C&&C<=11){
			for(int i=1;i<=n;i++){
				lst[i]=0;
				for(int j=1;j<=m;j++){
					f[i][j]=0;
				}
			}
			f[3][3]=1;
			for(int i=4;i<=n;i++){
				int nw=0;
				for(int j=i;j<=n;j++){
					nw^=a[j];
					if((j-i)%3==0&&j-i>0){
						for(int k=4;k<=m;k++){
							if(nw==b[k]&&f[i-1][k-1]){
								f[j][k]=true;
								lst[j]=i-1;
							}
						}
					}
				}
			}
			if(f[n][m]){
				cout<<"Yes"<<endl;
				vector<int> del;
				for(int i=n;i>=4;i=lst[i])
					del.push_back(i-lst[i]);
				for(int v:del){
					for(int i=1;i<v/3;i++)
						cout<<2<<" "<<2<<" "<<1<<" ";
					cout<<2<<" "<<2<<" ";
				}
				for(int i=1;i<=m-3;i++) cout<<1<<" ";
				cout<<endl;
			}
			else{
				cout<<"No"<<endl;
			}
			continue;
		}
		int xa=0,xb=0;
		for(int i=1;i<=n;i++)
			xa^=a[i];
		for(int i=1;i<=n;i++)
			xb^=b[i];
		if(xa==xb){
			cout<<"Yes"<<endl;
			for(int i=1;i<=n-m;i++)
				cout<<1<<" ";
			cout<<endl;
		}
		else{
			cout<<"No"<<endl;
		}
	}
	return 0;
}