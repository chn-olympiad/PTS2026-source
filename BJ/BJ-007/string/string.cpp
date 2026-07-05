#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int,int> pii;
#define fi first
#define se second
#define mkp make_pair
#define pub push_back
#define all(x) x.begin(),x.end()
#define Cl(x) memset(x,0,sizeof(x))
const int DC=1;
const ll mod=998244353;
const int N=0;

int cid;
int n,k;
string s;
int nxt[205],dep[205];
int adv[205][2];
int calc(int p,char c){
	// string s0=s.substr(1,p),s1=s0+c;
	int ans=0;
	while(p){
		if(p<n)ans+=c<s[p+1];
		p=nxt[p];
	}
	return ans;
}
struct sta{
	int ans,le,p;bool hv;
	bool operator<(const sta&b)const{
		return mkp(ans,mkp(le,mkp(p,hv)))<mkp(b.ans,mkp(b.le,mkp(b.p,b.hv)));
	}
};
sta trans(sta st,char c){
	st.le+=adv[st.p][c-48];
	while(st.p&&(st.p==n||s[st.p+1]!=c))st.p=nxt[st.p];
	if(s[st.p+1]==c)++st.p;
	st.le+=c<s[1];
	st.hv|=st.p==n;
	st.ans+=st.le+dep[st.p]-(st.p==n);
	return st;
}
ll hsh(sta st){return ((st.ans*10000ll+st.le)*201+st.p)*2+st.hv;}
unordered_map<ll,pair<char,sta>>stas;

void __INIT__(){ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);}
void __SOLVE__(){
	cin>>n>>k>>s;
	s=" "+s;
	nxt[0]=-1,nxt[1]=0;dep[1]=1;
	for(int i=2,p=0;i<=n;i++){
		while(p&&(p==n||s[p+1]!=s[i]))p=nxt[p];
		nxt[i]=p+=s[p+1]==s[i];
		dep[i]=dep[p]+1;
	}
	for(int i=0;i<=n;i++)for(int c=0;c<2;c++)adv[i][c]=calc(i,c+'0');
	stas.clear();
	stas[hsh({0,0,0,0})]={0,{0,0,0,0}};
	vector<sta>nw,cr;
	nw.push_back({0,0,0,0});
	int rd;
	sta fnl={-1,0,0};
	for(rd=1;rd<=10000;++rd)if(nw.size()){
		cr.swap(nw),nw.clear();
		for(auto st:cr){
			for(auto c:{'0','1'}){
				sta res=trans(st,c);
				if(res.ans==k&&res.hv){
					fnl=res;
					stas[hsh(fnl)]={c,st};
					break;
				}
				if(res.ans+res.le>k)continue;
				if(!stas.count(hsh(res)))
					stas[hsh(res)]={c,st},nw.push_back(res);
			}
			if(fnl.ans==k)break;
		}
		if(fnl.ans==k)break;
	}
	if(fnl.ans!=k)cout<<"Impossible\n";
	else{
		vector<char>res;
		for(ll h;stas[h=hsh(fnl)].fi;)
			res.push_back(stas[h].fi),fnl=stas[h].se;
		reverse(all(res));
		for(auto i:res)cout<<i;
		cout<<"\n";
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	__INIT__();
	int T;DC?cin>>cid>>T,1:T=1;
	for(int i=1;i<=T;i++)__SOLVE__();
	return 0;
}