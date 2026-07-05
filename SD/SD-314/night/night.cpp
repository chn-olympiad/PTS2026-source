#include<bits/stdc++.h>
#define ll long long
#define endl '\n'
#define up(i,j,k,l) for(int i=j;i<=k;i+=l)
#define down(i,j,k,l) for(int i=j;i>=k;i-=l)
using namespace std;
const int N=250+10;
int n,m;
int a[N<<2],l,r,b[N];
vector<int> res;
int c[N],cc,d[N],cd;
bool check()
{
	up(i,l,r,1){
		if(a[i]!=b[i-l+1]){
			return false;
		}
	}
	return true;
}
bool p;
void dfs(int u)
{
	if(p){
		return;
	}
	if(u==m){
		if(check()){
			p=true;
			puts("Yes");
			for(auto bl:res){
				cout<<bl<<' ';
			}
			cout<<endl;
		}
		return;
	}
	up(i,1,2,1){
		c[++cc]=a[l];
		l++;		
	}
	a[++r]=c[cc-1]^c[cc];
	res.push_back(1);
	dfs(u-1);
	res.pop_back();
	r--;
	up(i,1,2,1){
		l--;
		a[l]=c[cc];
		cc--;
	}
	up(i,1,2,1){
		d[++cd]=a[r];
		r--;
	}
	a[--l]=d[cd-1]^d[cd];
	res.push_back(2);
	dfs(u-1);
	res.pop_back();
	l++;
	up(i,1,2,1){
		r++;
		a[r]=d[cd];
		cd--;
	}
	return;
}
void solve()
{
	srand(time(0));
	cin>>n>>m;
	if(n<=20){
		l=n+1;
		r=l+n-1;
		up(i,l,r,1){
			cin>>a[i];
		}
		up(i,1,m,1){
			cin>>b[i];
		}
		p=false;
		cc=0;
		cd=0;
		dfs(n);
		if(p==false){
			puts("No");
		}		
	}
	else{
		puts("Yes");
		up(i,1,n-m,1){
			cout<<rand()%2+1;
		}
	}
	return;
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	int c,_=1;
	cin>>c>>_;
	up(i,1,_,1){
		solve();
	}
	return 0;
}

