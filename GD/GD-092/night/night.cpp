#include<bits/stdc++.h>
using namespace std;
#define MAXN 255
int n,m;
int a[MAXN],b[MAXN];
vector<int>tmp;
vector<int>st;
bool fl=false;
void dfs(vector<int>tmp,vector<int>&to){
	if(tmp==to){
		fl=true;
		cout<<"Yes\n";
		for(int i=0;i<(int)st.size();++i){
			cout<<st[i]<<" \n"[i+1==(int)st.size()];
		}
		return;
	}
	if(tmp.size()==to.size())return;
	if(fl)return;
	vector<int>tt;tt.reserve(tmp.size()-1);
	for(int i=1;!fl&&i<3;++i){
		st.emplace_back(i);
		if(i==1){
			tt=vector<int>(tmp.begin()+2,tmp.end());
			tt.emplace_back(tmp[0]^tmp[1]);
			dfs(tt,to);
		}
		else{
			tt={tmp.back()^tmp[tmp.size()-2]};
			for(int i=0;i<(int)tmp.size()-2;++i)tt.emplace_back(tmp[i]);
			dfs(tt,to);
		}
		st.pop_back();
	}
}
int s[MAXN];
int flg1[MAXN][MAXN];
int flg2[MAXN][MAXN];
bool f[MAXN][MAXN];
bool g[MAXN][MAXN][3];
vector<int>pre[MAXN][MAXN];
int id1;
void work(int j,int i,int tp){
	if(g[j][i][tp])return;
//	cerr<<j<<' '<<i<<' '<<tp<<'\n';
	if(i==0){
		fl=true;
//		cerr<<"!\n";
		vector<pair<int,int> >tmp;
		for(int i=0;i<(int)st.size();++i){
			tmp.emplace_back((i+1<(int)st.size()?st[i+1]:0)+1,st[i]);
		}
		reverse(tmp.begin(),tmp.end());
//		cerr<<'!'<<tp<<'\n';
//		for(auto it:tmp){
//			cerr<<it.second-it.first+1;
//			if(it.first<=id1&&id1<=it.second){
//				cerr<<'!'<<id1-it.first;
//			}
//			cerr<<' ';
//		}
//		cerr<<'\n';
//		for(auto it:tmp){
//			int t=0;
//			for(int i=it.first;i<=it.second;++i)t^=a[i];
//			cerr<<it.first<<','<<it.second<<','<<t;
//			cerr<<' ';
//		}
//		cerr<<'\n';
		int msk=0;
		if(tp==1){
			msk=3;
			reverse(tmp.begin(),tmp.end());
			for(auto&it:tmp){
				swap(it.first,it.second);
				it.first=n-it.first+1;
				it.second=n-it.second+1;
			}
			id1=n-id1+1;
		}
		auto i1d=upper_bound(tmp.begin(),tmp.end(),make_pair(id1,n+1))-tmp.begin()-1;
		int tfl=((i1d!=tmp.size()-1)<<1)|(i1d!=0);
		int len=tmp[i1d].second-tmp[i1d].first+1;
		int idx=id1-tmp[i1d].first;
		vector<int>ans;
		while(len>1){
			if((flg1[len-1][idx+1]&tfl)==tfl&&flg1[len-1][idx+1]){
				++idx;
				--len;
				ans.emplace_back(1);
			}
			else{
				idx-=2;
				--len;
				ans.emplace_back(2);
			}
			if((tfl&2)&&len==idx){
				tfl^=2;
				int c=0;
				for(int i=i1d+1;i<(int)tmp.size();++i){
					int l=tmp[i].second-tmp[i].first+1;
					if(l>1){
						while(l>1){
							ans.emplace_back(1);
							ans.emplace_back(1);
							if(l!=4)ans.emplace_back(2);
							l-=3;
						} 
						++c;
					}
					else break;
				}
				while(c--)ans.emplace_back(2);
			}
		}
		for(int i=i1d-1;i>=0;--i){
			int l=tmp[i].second-tmp[i].first+1;
			while(l>=2){
				ans.emplace_back(2);
				ans.emplace_back(2);
				ans.emplace_back(1);
				l-=3;
			}
			ans.emplace_back(2);
		}
		cout<<"Yes\n";
		for(auto it:ans){
			cout<<(it^msk)<<' ';
		}
		cout<<'\n';
		return;
	}
	g[j][i][tp]=true;
	st.emplace_back(i);
	for(auto v:pre[j][i]){
		if(v<id1&&id1<=i){
			bool need_bk=(i<n);
			bool need_fr=(v>0);
			if((tp==1?flg1:flg2)[i-v][id1-v-1]){
//				cerr<<v<<' '<<i<<'\n';
				auto t=(tp==1?flg1:flg2)[i-v][id1-v-1];
//				cerr<<t<<'\n';
				if((!need_bk||(t&2))&&(!need_fr||(t&1))){
//					cerr<<j<<' '<<i<<' '<<tp<<" -> "<<j-1<<' '<<v<<' '<<(tp^3)<<'\n';
					work(j-1,v,tp^3);
				}
			}
		}
		else{
			if((i-v)%3==tp&&(i-v!=1||i+st.size()==n)){
//					cerr<<j<<' '<<i<<' '<<tp<<" -> "<<j-1<<' '<<v<<' '<<(tp)<<'\n';
				work(j-1,v,tp);
			}
		}
		if(fl)break;
	} 
	st.pop_back();
}
void solve(){
	cin>>n>>m;
	{
		int s=0;
		for(int i=1;i<=n;++i)cin>>a[i],s^=a[i];
		for(int i=1;i<=m;++i)cin>>b[i],s^=b[i];
		if(s){
			cout<<"No\n";
			return;
		}
	}
	if(n<=16){
		vector<int>to(b+1,b+m+1);
		fl=false;
		dfs(vector<int>(a+1,a+n+1),to);
		if(!fl){
			cout<<"No\n";
		}
		return;
	}
	fl=false;
	for(int j=1;j<=m;++j)b[j]^=b[j-1];
	for(int j=1;j<=n;++j){
//		id1=(n-j+1)%n+1;
		{
			s[0]=0;
			for(int i=1;i<=n;++i){
				s[i]=s[i-1]^a[1+(i-1+j-1)%n];
			}
			s[n+1]=0;
		}
		for(int j=0;j<=m;++j){
			for(int i=0;i<=n;++i){
				f[j][i]=false;
				pre[j][i].clear();
			}
		}
		f[0][0]=true;
		for(int j=0;j<m;++j){
			int t=1;
			for(int i=0;i<=n;++i)if(f[j][i]){
				while(t<=n&&(s[t]!=b[j+1]||t<=i))++t;
				if(t<=n){
					for(int k=t;k<=n;++k)if(s[k]==b[j+1]){
						f[j+1][k]=true;
						pre[j+1][k].emplace_back(i);
					}
				}
			}
		}
		if(f[m][n]){
//			cerr<<"!!!"<<j<<'\n';
			id1=(n-j+1)%n+1;
			for(int j=0;j<=m;++j){
				for(int i=0;i<=n;++i)g[j][i][1]=g[j][i][2]=false;
			}
			work(m,n,1);
			if(!fl){
				for(int j=0;j<=m;++j){
					for(int i=0;i<=n;++i)g[j][i][1]=g[j][i][2]=false;
				}
				work(m,n,2);
			}
		}
		if(fl)break; 
	}
	if(!fl)cout<<"No\n";
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	flg1[1][0]=1;
	flg2[1][1]=2;
	for(int j=2;j<=250;++j){
		for(int i=0;i<=j;++i){
			if(i+1<=j-1){
				flg1[j][i]|=flg1[j-1][i+1];
				flg2[j][i]|=flg2[j-1][i+1];
			}
			if(i-2>=0){
				flg1[j][i]|=flg1[j-1][i-2];
				flg2[j][i]|=flg2[j-1][i-2];
			}
		}
		if(flg1[j][0])flg1[j][0]|=1;
		if(flg1[j][j])flg1[j][j]|=2;
		if(flg2[j][0])flg2[j][0]|=1;
		if(flg2[j][j])flg2[j][j]|=2;
	} 
//	cerr<<flg1[3][0]<<' '<<flg2[3][0]<<'\n';
	int c,t;cin>>c>>t;
//	t=4;
	while(t--)solve();
}
