#include <bits/stdc++.h>
using namespace std;
const int maxn=260;
int sid,T,a[maxn],b[maxn],n,m,val,op,pre[maxn],x,y,d[20][20],ff[20],xx,yy;
map<int,int>vis;
inline void dfs(int q){
	if(q==m){
		for(int i=1;i<=m;i++){
			if(d[q][i]!=b[i]){
				return;
			}
		}
		op=1;
		return;
	}
	for(int i=1;i<=q-2;i++){
		d[q-1][i]=d[q][i+2];
	}
	d[q-1][q-1]=d[q][1]^d[q][2];
	ff[q]=1;
	dfs(q-1);
	if(op){
		return;
	}
	for(int i=2;i<=q-1;i++){
		d[q-1][i]=d[q][i-1];
	}
	d[q-1][1]=d[q][q-1]^d[q][q];
	ff[q]=2;
	dfs(q-1);
	return;
}
inline void get(int i,int j){
	x=i,y=n-j+1;
	while(x>1||y>1){
		if(x>1){
			for(int i=1;i<=x/2;i++){
				cout<<1<<' ';
			}
			y+=x/2;
			x&=1;
		}
		if(y>1){
			for(int i=1;i<=y/2;i++){
				cout<<2<<' ';
			}
			x+=y/2;
			y&=1;
		}
	}
	if(x==1){
		x=0,y=j-i-1;
	}
	else{
		x=j-i-1,y=0;
	}
	while(x>1||y>1){
		if(x>1){
			for(int i=1;i<=x/2;i++){
				cout<<1<<' ';
			}
			y+=x/2;
			x&=1;
		}
		if(y>1){
			for(int i=1;i<=y/2;i++){
				cout<<2<<' ';
			}
			x+=y/2;
			y&=1;
		}
	}
	cout<<'\n';
	return;
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>sid>>T;
	while(T--){
		val=0;
		cin>>n>>m;
		for(int i=1;i<=n;i++){
			cin>>a[i];
			val^=a[i];
			pre[i]=pre[i-1]^a[i];
		}
		for(int i=1;i<=m;i++){
			cin>>b[i];
			val^=b[i];
		}
		if(val){
			cout<<"No\n";
			continue;
		}
		if(sid==3){
			cout<<"Yes\n";
			for(int i=n;i>1;i--){
				cout<<1<<' ';
			}
			cout<<'\n';
			continue;
		}
		if(n<=16){
			op=0;
			for(int i=1;i<=n;i++){
				d[n][i]=a[i];
			}
			dfs(n);
			if(op){
				cout<<"Yes\n";
				for(int i=n;i>m;i--){
					cout<<ff[i]<<' ';
				}
				cout<<'\n';
			}
			else{
				cout<<"No\n";
			}
			continue;
		}
		if(sid<=6){
			op=0;
			for(int i=0;i<=n;i++){
				for(int j=i+2;j<=n+1;j++){
					x=i,y=n-j+1;
					while(x>1||y>1){
						if(x>1){
							y+=x/2;
							x&=1;
						}
						if(y>1){
							x+=y/2;
							y&=1;
						}
					}
					xx=0,yy=j-i-1;
					while(xx>1||yy>1){
						if(xx>1){
							yy+=xx/2;
							xx&=1;
						}
						if(yy>1){
							xx+=yy/2;
							yy&=1;
						}
					}
					if(xx==1&&yy==1){
						continue;
					}
					if(xx==1){
						swap(x,y);
					}
					if((pre[i]^pre[n]^pre[j-1])==b[1]&&x==1&&y==0){
						op=1;
						cout<<"Yes\n";
						get(i,j);
						break;
					}
					if((pre[i]^pre[n]^pre[j-1])==b[2]&&x==0&&y==1){
						op=1;
						cout<<"Yes\n";
						get(i,j);
						break;
					}
				}
				if(op){
					break;
				}
			}
			if(!op){
				cout<<"No\n";
			}
			continue;
		}
	}
	return 0;
}
