#include <iostream>
#include <queue>
#include <map>
#include <algorithm>

using namespace std;

const int N=155;

int c,t,n,k,nxt[N],to[N][2],dep[N];
struct S{
	int k,ok,hav,s;
	bool operator<(const S &x) const{
		if (k^x.k) return k<x.k;
		if (ok^x.ok) return ok<x.ok;
		if (hav^x.hav) return hav<x.hav;
		return s<x.s;
	}
};
map<S,int> dis,lc;
map<S,S> lst;
string s;

void bf(){
	for (int d=s.size();d<=15;d++){
		string t(d,'0');
		for (int ss=0;ss<1<<d;ss++){
			for (int i=0;i<d;i++)
				t[i]='0'+(ss>>i&1);
			if (t.find(s)==-1)
				continue;
			int cnt=0;
			for (int l=0;l<d;l++)
				for (int r=l;r<d;r++)
					cnt+=t.substr(l,r-l+1)<s;
			if (cnt==k)
				return (void)(cout<<t<<"\n");
		}
	}
	cout<<"Impossible\n";
}

void work(){
	cin>>n>>k>>s;
	if (c<=3)
		return bf();
//	s=" "+s+" ";
//	for (int i=2,j=0;i<=n;i++){
//		while (j&&s[i]!=s[j+1]) j=nxt[j];
//		j+=s[i]==s[j+1],nxt[i]=j;
//	}
//	for (int i=1;i<=n;i++){
//		dep[i]=0;
//		for (int j=i;j;j=nxt[j])
//			dep[i]++;
//	}
//	for (int i=0;i<=n;i++){
//		int j=i;
//		while (j&&s[j+1]!='0') j=nxt[j];
//		j+=s[j+1]=='0',to[i][0]=j;
//		j=i;
//		while (j&&s[j+1]!='1') j=nxt[j];
//		j+=s[j+1]=='1',to[i][1]=j;
//	}
//	queue<S> q;
//	dis.clear(),lst.clear(),lc.clear(),q.push({0,0,0,0}),dis[{0,0,0,0}]=0;
//	while (q.size()){
//		S u=q.front(),tmp=u;
//		q.pop();
//		cout<<u.k<<" "<<u.ok<<" "<<u.hav<<" "<<u.s<<": "<<dis[u]<<" "<<dis[lst[u]]<<"\n";
//		if (u.k==k&&u.hav){
//			string t="";
//			while (lc[u]) cout<<(char)(lc[u]-1-'0'),u=lst[u];
//			reverse(t.begin(),t.end()),cout<<t<<"\n";
//			return;
//		}
//		if (u.k>k)
//			continue;
//		int nk=u.k+u.ok,nok=u.ok,ns=to[u.s][0],nhav=u.hav||ns==n;
//		if (u.s==n)
//			u.s=nxt[u.s];
//		if (s[u.s+1]=='1') nk+=dep[u.s],nok+=dep[u.s];
//		else nk+=dep[u.s]-(ns==n&&dep[u.s]);
//		if (s[1]=='1') nk++,nok++;
//		else if (n>1) nk++;
//		S now={nk,nok,nhav,ns};
//		if (!dis.count(now))
//			dis[now]=dis[u]+1,lst[now]=u,lc[now]=1,q.push(now);
//		
//		u=tmp,nk=u.k+u.ok,nok=u.ok,ns=to[u.s][1],nhav=u.hav||ns==n;
//		if (u.s==n)
//			u.s=nxt[u.s];
//		if (s[u.s+1]=='1') nk+=dep[u.s]-(ns==n&&dep[u.s]);
//		if (s[1]=='1'&&n>1) nk++;
//		now={nk,nok,nhav,ns};
//		if (!dis.count(now))
//			dis[now]=dis[u]+1,lst[now]=u,lc[now]=2,q.push(now);
//	}
//	cout<<"Impossible\n";
}

int main(){
	freopen("string.in","r",stdin),freopen("string.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	cin>>c>>t;
	while (t--)
		work();
	return 0;
}
/*
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100
*/
