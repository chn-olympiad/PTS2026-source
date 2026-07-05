#include<bits/stdc++.h>

using namespace std;

ifstream fin("string.in");
ofstream fout("string.out");
#define cin fin
#define cout fout
#define endl '\n'

const int N=2e2+9;
const int K=3e3+9;

char s[N],ans[K];
int n,k;

inline bool Cmp(string s,string t){
	for(int i=0;i<min(s.size(),t.size());i++){
		if(s[i]<t[i]) return 1;
		if(t[i]<s[i]) return 0;
	}
	return s.size()<t.size();
}
inline bool Check(){
	if(n==1&&s[1]=='0'&&k) return 0;
	vector<string> v;
	for(int i=1;i<=n;i++){
		for(int j=i;j<=n;j++) v.push_back(string(s+i,s+j+1));
	}
	sort(v.begin(),v.end(),Cmp);
	int t=lower_bound(v.begin(),v.end(),string(s+1,s+n+1),Cmp)-v.begin();
	return t<=k;
}

namespace Brute{
	const int N=55;
	const int K=2009;
	const int S=65;
	const int M=609;

	bitset<K> f[M][2][N][S];
	int nxt[N][2],c[N][2],prv[N],l[N],B;
	inline void Init(){
		for(int i=0;i<=n;i++){
			for(int t:{0,1}){
				string tmp(s+1,s+i+1);
				tmp.push_back('0'+t);
				for(int j=min<int>(n,tmp.size());~j;j--){
					if(string(tmp.end()-j,tmp.end())==string(s+1,s+j+1)){
						nxt[i][t]=j;
						break ;
					}
				}
				c[i][t]=0;
				for(int j=1;j<=tmp.size();j++){
					if(Cmp(string(tmp.end()-j,tmp.end()),string(s+1,s+min(n,j)+1))) c[i][t]++;
				}
			}
		}
		for(int i=n;i>=0;i--){
			for(int t:{0,1}){
				if(i) c[i][t]-=c[i-1][s[i]-'0'];
			}
		}
		for(int i=1;i<=n;i++){
			for(int j=i-1;~j;j--){
				if(string(s+i-j+1,s+i+1)==string(s+1,s+j+1)){
					prv[i]=j;
					l[i]=l[j]+(i!=n);
					break ;
				}
			}
		}
	}
	inline void Find(int &_m,int &_t,int &_p,int &_o,int &_i){
		int m=0;
		B=sqrt(2*k);
		f[m][0][0][0][0]=1;
		for(;;m++){
			if(m+1>=M){
				_m=-1;
				return ;
			}
			for(int t:{0,1}){
				for(int p=0;p<=n;p++){
					for(int o=0;o<=B;o++){
						for(int i=f[m][t][p][o]._Find_first();i<=k;i=f[m][t][p][o]._Find_next(i)){
							if(t&&i==k){
								_m=m,_t=t,_p=p,_o=o,_i=i;
								return ;
							}
							for(int r:{0,1}){
								int q=nxt[p][r];
								if(i+o+c[p][r]+l[q]<=k) f[m+1][t|(q==n)][q][o+c[p][r]][i+o+c[p][r]+l[q]]=1;
							}
						}
					}
				}
			}
		}
	}
	inline void Decode(int &_m,int &_t,int &_p,int &_o,int &_i){
		for(int m=_m-1;~m;m--){
			bool flag=0;
			for(int t:{0,1}){
				for(int p=0;p<=n;p++){
					for(int o=0;o<=B;o++){
						for(int i=f[m][t][p][o]._Find_first();i<=k;i=f[m][t][p][o]._Find_next(i)){
							for(int r:{0,1}){
								int q=nxt[p][r];
								if(((t|(q==n))==_t)&&(q==_p)&&(o+c[p][r]==_o)&&(i+o+c[p][r]+l[q]==_i)){
									flag=1;
									_t=t,_p=p,_o=o,_i=i;
									ans[m+1]=r+'0';
									break ;
								}
							}
							if(flag) break ;
						}
						if(flag) break ;
					}
					if(flag) break ;
				}
				if(flag) break ;
			}
		}
	}
	inline void Clear(int _m){
		for(int m=0;m<=_m;m++){
			ans[m]=0;
			for(int t:{0,1}){
				for(int p=0;p<=n;p++){
					for(int o=0;o<=B;o++) f[m][t][p][o].reset();
				}
			}
		}
		for(int i=0;i<=n;i++){
			for(auto t:{0,1}) nxt[i][t]=c[i][t]=0;
			prv[i]=l[i]=0;
		}
	}
	inline int Count(int m){
		vector<string> v;
		for(int i=1;i<=m;i++){
			for(int j=i;j<=m;j++) v.push_back(string(ans+i,ans+j+1));
		}
		sort(v.begin(),v.end(),Cmp);
		return lower_bound(v.begin(),v.end(),string(s+1,s+n+1),Cmp)-v.begin();
	}
	inline void Solve(){
		int m,t,p,o,i;
		Init();
		Find(m,t,p,o,i);
		if(!~m){
			cout<<"Impossible"<<endl;
			Clear(M-1);
			return ;
		}
		Decode(m,t,p,o,i);
		for(int i=1;i<=m;i++) cout<<ans[i];cout<<endl;
		// cerr<<Count(m)<<" / "<<k<<endl;
		Clear(m+1);
	}
}
namespace Zero{
	inline bool Check(){
		return count(s+1,s+n+1,'0')==n;
	}
	int f[K],g[K],prv[K];
	inline void Solve(){
		int lim=0;
		for(int i=1;i<=k;i++) f[i]=1e9+7;
		for(int i=1;;i++){
			lim=i;
			g[i]=g[i-1]+min(i,n-1);
			if(g[i]>k) break ;
		}
		for(int i=0;i<=k;i++){
			for(int j=1;j<=lim&&i+g[j]<=k;j++){
				if(i+g[j]==k&&j<n) continue ;
				if(f[i]+j+1<f[i+g[j]]){
					f[i+g[j]]=f[i]+j+1;
					prv[i+g[j]]=j;
				}
			}
		}

		int x=k,m=0;
		while(x){
			if(m) ans[++m]='1';
			for(int i=1;i<=prv[x];i++) ans[++m]='0';
			x-=g[prv[x]];
		}

		for(int i=1;i<=m;i++) cout<<ans[i];cout<<endl;
		// cerr<<Brute::Count(m)<<" / "<<k<<endl;
	}
}

inline void Solve(){
	cin>>n>>k;
	for(int i=1;i<=n;i++) cin>>s[i];

	if(!Check()){
		cout<<"Impossible"<<endl;
		return ;
	}

	if(Zero::Check()) Zero::Solve();
	else Brute::Solve();
}

signed main(){
	int c,T;
	cin>>c>>T;
	while(T--) Solve();
	
	return 0;
}