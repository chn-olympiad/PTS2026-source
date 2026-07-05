#include<bits/stdc++.h>
#define int long long
using namespace std;
const int mod=998244353;
struct node {
	int p,q;
} p[5005],cnt[5005],s[5005][5005],ans1;
const node on={1,1};
const node zer={0,1};
int c,t;
int n,u,v;
int fa[5005];
int leaf[5005],leaf_num;
int ans;
vector <int> E[5005],e[5005];
void dividing_line () {
	cout<<endl<<"--------------------------"<<endl;
	return ;
}
int fast_pow (int a,int b) {
	if(!b) {
		return 1;
	}
	int tmp=fast_pow(a,b/2)%mod;
	if(b%2) {
		return (tmp*tmp%mod)*a%mod;
	}
	else {
		return tmp*tmp%mod;
	}
}
node add (node a,node b) {
	node res;
	res.q=a.q*b.q;
	res.p=(a.p*b.q)+(b.p*a.q);
	res.q%=mod;
	res.p%=mod;
	if(res.p==0) {
		res=zer;
		return res;
	}
	/*
	int d=__gcd(res.p,res.q);
	res.p/=d;
	res.q/=d;
	*/
	return res;
}
node deltaa1 (node a) {
	node res;
	res=a;
	res.p=res.q-res.p;
	res.q%=mod;
	res.p=(res.p+mod)%mod;
	if(res.p==0) {
		res=zer;
		return res;
	}
	/*
	int d=__gcd(res.p,res.q);
	res.p/=d;
	res.q/=d;
	*/
	return res;
}
node multi (node a,node b) {
	node res;
	res.q=a.q*b.q;
	res.p=a.p*b.p;
	res.q%=mod;
	res.p%=mod;
	if(res.p==0) {
		res=zer;
		return res;
	}
	/*
	int d=__gcd(res.p,res.q);
	res.q/=d;
	res.p/=d;
	*/
	return res;
}
node divide (node a,node b) {
	node res;
	res.q=a.q*b.p;
	res.p=a.p*b.q;
	res.q%=mod;
	res.p%=mod;
	if(res.p==0) {
		res=zer;
		return res;
	}
	/*
	int d=__gcd(res.p,res.q);
	res.q/=d;
	res.p/=d;
	*/
	return res;
}
void build_tree (int u) {
	//cout<<u<<endl;
	for(int i=0;i<E[u].size();i++) {
		if(E[u][i]==fa[u]) {
			continue;
		}
		e[u].push_back(E[u][i]);
		fa[E[u][i]]=u;
		build_tree(E[u][i]);
	}
	return ;
}
void get_p (int u) {
	cnt[u].p=0;
	cnt[u].q=1;
	p[u].p=0;
	p[u].q=1;
	node res;
	res.p=0;
	res.q=1;
	for(int i=0;i<e[u].size();i++) {
		get_p(e[u][i]);
		res=add(res,cnt[e[u][i]]);
	}
	for(int i=0;i<e[u].size();i++) {
		p[e[u][i]]=divide(cnt[e[u][i]],res);
		cnt[u]=add(cnt[u],multi(cnt[e[u][i]],p[e[u][i]]));
	}
	cnt[u].p+=cnt[u].q;
	return ;
}
void get_ans (int u,node ze) {
	//cout<<u<<endl;
	if(u==1) {
		s[u][0]=on;
		//dividing_line();
	}
	else {
		for(int i=0;i<=n;i++) {
			s[u][i]=s[fa[u]][i];
		}
		for(int i=n;i>0;i--) {
			s[u][i]=add(multi(s[u][i],deltaa1(p[u])),multi(s[u][i-1],p[u]));
		}
		s[u][0]=multi(ze,deltaa1(p[u]));
		node tmp;
		for(int i=0;i<=n;i++) {
			tmp.q=s[u][i].q;
			tmp.p=tmp.q*i;
			ans1=add(ans1,multi(s[u][i],tmp));
		}
	}
	for(int i=0;i<e[u].size();i++) {
		get_ans(e[u][i],ze);
	}
	return ;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>t;
	while(t--) {
		cin>>n;
		ans1.p=0;
		ans1.q=1;
		fa[1]=0;
		for(int i=1;i<=n;i++) {
			e[i].clear();
			E[i].clear();
		}
		for(int i=1;i<n;i++) {
			cin>>u>>v;
			E[u].push_back(v);
			E[v].push_back(u);
		}
		for(int i=1;i<=n;i++) {
			p[i]=zer;
			cnt[i]=zer;
			for(int j=1;j<=n;j++) {
				s[i][j].p=0;
				s[i][j].q=1;
			}
		}
		//dividing_line();
		build_tree(1);
		//dividing_line();
		//cout<<"----------------------------------"<<endl;
		get_p(1);
		/*
		for(int i=1;i<=n;i++) {
			cout<<p[i].p<<" "<<p[i].q<<endl;
		}
		*/
		for(int i=1;i<=n;i++) {
			p[i]=deltaa1(p[i]);
		}
		//dividing_line();
		get_ans(1,on);
		//dividing_line();
		/*
		for(int i=1;i<=n;i++) {
			for(int j=0;j<=n;j++) {
				cout<<s[i][j].p<<" "<<s[i][j].q<<"	";
			}
			cout<<endl;
		}
		*/
		ans=((ans1.p)%mod)*fast_pow(ans1.q,mod-2)%mod;
		cout<<ans<<"\n";
		//cout<<ans1.p<<" "<<ans1.q<<endl;
		//cout<<on.p<<" "<<on.q<<endl;
		//cout<<35*fast_pow(6,mod-2)%mod;
	}
	return 0;
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8

0 2
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/
