#include<bits/stdc++.h>
using namespace std;
#define MAXN 3005
int n,k;
int a[MAXN];
int f[MAXN],g[MAXN];
int getv(string&s){
	int res=0;
	for(int j=0;j<(int)s.size();++j){
		bool fl=true;
		for(int i=0;i<n&&j+i<(int)s.size();++i){
			if((s[j+i]^'0')!=a[i+1]){
				fl=false;
				if((s[i+j]^'0')<a[i+1]){
					res+=s.size()-j;
				}
				else{
					res+=i;
				}
				break;
			}
		}
		if(fl){
			int tmp=s.size()-j;
			tmp=min(tmp,n-1);
//			if(tmp==n)--tmp;
			res+=tmp;
		}
//		cerr<<'!'<<j<<' '<<res<<'\n';
	}
//	cerr<<s<<' '<<res<<'\n'
	return res;
}
map<int,string>mp[MAXN];

void solve(){
	cin>>n>>k;
	bool fl=true;
	bool fl2=true;
	string s;
	for(int i=1;i<=n;++i){
		char ch;cin>>ch;
		s.push_back(ch);
		a[i]=ch^'0';
		fl=fl&&!a[i];
		fl2=fl2&&a[i];
	}
	if(fl){
		f[0]=0x3fffffff;
		g[0]=0;
		for(int i=1;i<=k;++i)g[i]=g[i-1]+min(i,n-1),f[i]=0x3fffffff;
		for(int i=n;i<=k;++i){
			if(g[i]>k)break;
			f[g[i]]=i;
		}
		for(int i=1;i<=k;++i){
			for(int j=1;j<=k&&g[j]<=i;++j){
				f[i]=min(f[i],f[i-g[j]]+j+1);
			}
		}
		if(f[k]>1e7){
			cout<<"Impossible\n";
		}
		else{
			int t=k;
			while(t){
				if(g[f[t]]==t){
					for(int i=0;i<f[t];++i){
						cout<<'0';
					}
					t=0;
				}
				else{
					for(int j=1;j<=k&&g[j]<=t;++j){
						if(f[t]==f[t-g[j]]+j+1){
							for(int i=0;i<j;++i)cout<<'0';
							cout<<'1';
							t-=g[j];
							break;
						}
					}
				}
			}
			cout<<'\n';
		}
		return;
	}
	if(n<=15&&k<=200){
		queue<pair<int,string> >q;
		q.push(make_pair(0,s));
		string t;
		int tp;
		while(!q.empty()){
			tp=q.front().first;
			t=q.front().second;q.pop();
			auto v=getv(t);
//			cerr<<t<<' '<<v<<'\n';
			if(v==k){
				cout<<t<<'\n';
				return;
			}
			if(v<k){
				if(!tp){
					q.push(make_pair(0,t+'0'));
					q.push(make_pair(0,t+'1'));
				}
				q.push(make_pair(1,'0'+t));
				q.push(make_pair(1,'1'+t));
			}
		}
		cout<<"Impossible\n";
		return;
	}
	int c0=0;
	vector<string>suf;
	for(int i=1;i<=n;++i){
		bool fl=true;
		for(int j=0;i+j<=n;++j){
			if(a[i+j]!=a[1+j]){
				fl=false;
				if(a[i+j]<a[1+j]){
					++c0;
//					cerr<<i<<' '<<n-i+1<<'\n';
					k-=n-i+1;
				}
				else{
//					cerr<<i<<' '<<j<<'\n';
					k-=j;
				}
				break;
			}
		}
		if(fl){
			if(i>1){
				k-=n-i+1;
				suf.emplace_back(s.substr(n-i+1));
			}
			else k-=n-1;
//			cerr<<i<<' '<<n-i+1-(i==1)<<'\n';
		}
	}
	sort(suf.begin(),suf.end());
	if(k<0){
		cout<<"Impossible\n";
		return;
	}
	{
		for(int i=1;i<=18;++i)mp[i].clear();
		queue<pair<int,string> >q;
		q.push(make_pair(0,string()));
		string tt;
		int r;
		while(!q.empty()){
			r=q.front().first;
			tt=q.front().second;
			q.pop();
			auto v=getv(tt);
			mp[tt.size()][r+v]=tt;
			if(tt.size()<=15u){
				tt.push_back('0');
				v=suf.end()-upper_bound(suf.begin(),suf.end(),tt);
				if(r>=v){
					q.push(make_pair(r+v,tt));
				}
				tt.pop_back();
				tt.push_back('1');
				v=suf.end()-upper_bound(suf.begin(),suf.end(),tt);
				if(r>=v){
					q.push(make_pair(r+v,tt));
				}
			}
		}
	}
	for(int len=n;len<=n+160;++len){
		
	}
	cout<<"Impossible\n";
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int c,t;cin>>c>>t;while(t--)solve();
} 
