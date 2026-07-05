#include<bits/stdc++.h>
using namespace std;
typedef unsigned long long ll;
typedef unsigned ui;
#define gc getchar()
#define pc(x) putchar(x)
inline int rd(){int x=0;char c=gc;while(c<48||c>57) c=gc;while(c>47&&c<58) x=(x<<3)+(x<<1)+(c^48),c=gc;return x;}
inline void ot(int x){if(x>9) ot(x/10),pc((x%10)^48);else pc(x^48);}
inline void ots(string s){for(int i=0;i<s.length();++i) pc(s[i]);}
int c,t,n,m,a[259],b[259];
typedef deque<int> node;
stack<int> s,S;
inline bool dfs(int n,int m,node A){
	if(!m){
		for(int i=0;i<A.size();++i) if(A[i]!=b[i]) return 0;
		while(!s.empty()) S.push(s.top()),s.pop();
		ots("Yes\n");
		while(!S.empty()) ot(S.top()),pc(' '),S.pop();
		pc('\n');
	}
	node c(A);
	c.push_back(c[0]^c[1]),c.pop_front(),c.pop_front(),s.push(1);
	if(dfs(n,m-1,c)) return 1;
	s.pop();
	c=A;
	c.t.push_front(c[c.size()-2]^c[c.size()-1]),c.pop_back(),c.pop_back();
	if(dfs(n,m-1,c)) return 1;
	s.pop();
	return 0;
}
int main(){
	freopen("night.in","r",stdin),freopen("night.out","w",stdout);
	c=rd(),t=rd();
	while(t--){
		n=rd(),m=rd();
		for(int i=1;i<=n;++i) a[i]=rd();
		for(int i=1;i<=m;++i) b[i]=rd();
		int o=0,p=0;
		for(int i=1;i<=n;++i) o^=a[i];
		for(int i=1;i<=m;++i) p^=b[i];
		if(o!=p){ots("No\n");continue;}
		if(m==1){ots("Yes\n");for(int i=1;i<n;++i) ots("1 ");ots("\n");continue;}
		if(n==m){bool flag=1;for(int i=1;i<=n;++i) if(a[i]!=b[i]){flag=0;break;}ots(flag?"Yes\n":"No\n");continue;}
		if(n<=16&&m<=16){while(!s.empty()) s.pop();while(!S.empty()) S.pop();if(!dfs(n,m,f)) ots("No\n");continue;}
		ots("No\n");
	}
	return 0;
}
/*#include<bits/stdc++.h>
using namespace std;
struct w{set<int> s;}b;
inline w g(w a,w b){w c({a.s});for(int i:b.s) c.s.insert(i);return c;}
struct node{deque<w> t;}a;
set<string> o[19];
inline void dfs(int n,int m,node a){
	//for(int i=1;i<m;++i) cout<<"  ";cout<<m<<"; ";for(auto i:a.t){for(int j:i.s) cout<<j<<",";cout<<"; ";}cout<<"\n";
	//cout<<m<<"; ";for(auto i:a.t) cout<<i.s.size()<<" ";cout<<"\n";
	string s="";for(auto i:a.t) s+=char(i.s.size()+48);o[m].insert(s);
	if(a.t.size()<2) return;
	node c(a);
	c.t.push_back(g(c.t[0],c.t[1])),c.t.pop_front(),c.t.pop_front();
	dfs(n,m+1,c);
	c=a;
	c.t.push_front(g(c.t[c.t.size()-2],c.t[c.t.size()-1])),c.t.pop_back(),c.t.pop_back();
	dfs(n,m+1,c);
}
int main(){
	int n=10;
	for(int i=1;i<=n;++i) b.s.clear(),b.s.insert(i),a.t.push_back(b);
	dfs(n,0,a);
	for(int i=0;i<n;++i) for(string j:o[i]) cout<<j<<"\n";
	return 0;
}*/