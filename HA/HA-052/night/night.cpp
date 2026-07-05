#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int c1,t;
int n,m;
int a[310],b[310],c[3010],l,r;
int pd=0,pt[310],now[310];

void dfs1(int len){
	if(len==m){
		int anss=1;
		for(int i=1,j=l;i<=m && j<=r;++i,++j){
			if(b[i]!=c[j]){
				anss=0;
				break;
			}
		}
		if(anss){
			pd=1;
			for(int i=1;i<=n-m;++i){
				pt[i]=now[i];
			}
		}
		return;
	}
	now[n-len+1]=1;
	int tmp1=c[l++];
	int tmp2=c[l++];
	c[++r]=tmp1^tmp2;
	dfs1(len-1);
	--r;
	c[--l]=tmp2;
	c[--l]=tmp1;
	if(pd) return;
	now[n-len+1]=2;
	tmp1=c[r--];
	tmp2=c[r--];
	c[--l]=tmp1^tmp2;
	dfs1(len-1);
	++l;
	c[++r]=tmp2;
	c[++r]=tmp1;
	return;
}

void sol1(){
	dfs1(n);
	if(pd){
		cout << "Yes\n";
		for(int i=1;i<=n-m;++i){
			cout << pt[i] << ' ';
		}
		cout << '\n';
	}else{
		cout << "No\n";
	}
	return;
}

int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> c1 >> t;
	while(t-->0){
		cin >> n >> m;
		r=n+n-1;l=n;
		pd=0;
		for(int i=1;i<=n;++i){
			cin >> a[i];
			c[i+n-1]=a[i];
		}
		for(int i=1;i<=m;++i){
			cin >> b[i];
		}
		if(c1<=2){
			sol1();
			continue;
		}else if(c1==3){
			int tmp=0;
			for(int i=1;i<=n;++i){
				tmp^=a[i];
			}
			if(tmp==b[1]){
				cout << "Yes\n";
				for(int i=1;i<=n-1;++i){
					cout << 1 << ' ';
				}
				cout << '\n';
			}else{
				cout << "No\n";
			}
			continue;
		}else if(m==1){
			int tmp=0;
			for(int i=1;i<=n;++i){
				tmp^=a[i];
			}
			if(tmp==b[1]){
				cout << "Yes\n";
				for(int i=1;i<=n-1;++i){
					cout << 1 << ' ';
				}
				cout << '\n';
			}else{
				cout << "No\n";
			}
			continue;
		}
		int tmp1=0,tmp2=0;
		for(int i=1;i<=n;++i){
			tmp1^=a[i];
		}
		for(int i=1;i<=m;++i){
			tmp2^=b[i];
		}
		if(tmp1!=tmp2){
			cout << "No\n";
			continue;
		}
		mt19937 mt(114514);
		int mfind=0;
		for(int i=1;i<=100;++i){
			for(int j=1;j<=n-m;++j){
				int tmp=mt()%2;
				++tmp;
				now[j]=tmp;
				if(tmp==1){
					int tmp1=c[l++];
					int tmp2=c[l++];
					c[++r]=tmp1^tmp2;
				}else{
					int tmp1=c[r--];
					int tmp2=c[r--];
					c[--l]=tmp1^tmp2;
				}
			}
			int fl=1;
			for(int i=1,j=l;i<=m;++i,++j){
				if(b[i]!=c[j]){
					fl=0;
					break;
				}
			}
			if(fl){
				mfind=1;
				for(int i=1;i<=n-m;++i){
					pt[i]=now[i];
				}
				break;
			}
		}
		if(mfind){
			cout << "Yes\n";
			for(int i=1;i<=n-m;++i){
				cout << pt[i] << ' ';
			}
			cout << '\n';
		}else{
			cout << "No\n";
		}
	}

	return 0;
}
//final ver.
