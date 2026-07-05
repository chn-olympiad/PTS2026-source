#include<bits/stdc++.h>
#include<iostream>
#define umap unordered_map
#define mset multiset
#define fi first
#define se second
#define pb push_back
#define mkp make_pair
#define yes cout<<"Yes"
#define no cout<<"No"
#define all(x) (x).begin(),(x).end()
#define tmax(a,b) (a)=max((a),(b))
#define tmin(a,b) (a)=min((a),(b))
#define cout(x) cout<<fixed<<setprecision(x)

using namespace std;
typedef long long LL;typedef pair<int,int> PII;
typedef vector<int> vi;typedef vector<PII> vp;
typedef array<int,3> a3;typedef vector<a3> va3;

const int N=2e2+5,K=3e3+5,Inf=1e9+7;
int c,n,k;
string s;

namespace sub1{
	void solve(){
		for(int ln=s.size();ln<=15;ln++){
			for(int sta=0;sta<(1<<ln);sta++){
				string t;
				for(int i=0;i<ln;i++){
					t.pb((char)((sta>>i&1)+'0'));
				}
				bool ok=0;
				for(int i=0;i<ln;i++){
					bool flag=1;
					for(int j=0;j<n;j++){
						if(t[i+j]!=s[j]){
							flag=0;
							break;
						}
					}
					if(flag){
						ok=1;
						break;
					}
				}
				if(!ok){
					continue;
				}
				int res=0;
				for(int l=0;l<ln;l++){
					for(int r=l,i=0;r<ln&&i<n;r++,i++){
						if(s[i]<t[r]){
							break;
						}
						if(s[i]>t[r]){
							res+=ln-r;
							break;
						}
						if(i<n-1) res++;
					}
//					cout<<l<<","<<res<<";";
				}
//				cout<<t<<" "<<res<<"\n";
				if(res==k){
					cout<<t<<"\n";
					return;
				}
			}
		}
		cout<<"Impossible\n";
	}
}
namespace sub2{
	int f[55][2005],frm[55][2005];
	int get(int l,int r){
		tmax(l,1);
		if(l>r) return 0;
		return (LL)(l+r)*(r-l+1)/2;
	}
	void solve(){
		int fival=get(2,n);
		if(n==1||fival>k){
			cout<<"Impossible\n";
			return;
		}
		memset(f,0x3f,sizeof f);
		for(int i=n;get(i-n+2,i)<=k;i++){
			f[1][get(i-n+2,i)]=i+1;
			frm[1][get(i-n+2,i)]=i;
		}
		PII mi={Inf,Inf};
		for(int i=2;i<=n;i++){
			for(int j=1,now;get(j-n+2,j)<=k-fival;j++){
				now=get(j-n+2,j);
				for(int o=fival+now;o<=k;o++){
					if(f[i][o]>f[i-1][o-now]+j+1){
						f[i][o]=f[i-1][o-now]+j+1;
						frm[i][o]=j;
					}
				}
			}
		}
		for(int i=1;i<=n;i++){
			tmin(mi,mkp(f[i][k],i));
		}
//		cout<<mi.fi<<"!!!\n";
		if(mi.fi==Inf){
			cout<<"Impossible\n";
			return;
		}
		string ans;
		for(int i=mi.se,j=k;i>=1;i--){
			int op=frm[i][j],now=get(op-n+2,op);
//			cout<<op<<" ";
			for(int o=1;o<=op;o++){
				ans.pb('0');
			}
			ans.pb('1');
			j-=now;
		}
		ans.pop_back();
		reverse(all(ans));
		cout<<ans<<"\n";
	}
}

void clear(){
}
void solve(){
	cin>>n>>k>>s;
	if(c>=1&&c<=3){
		sub1::solve();
	}else if(c>=4&&c<=6){
		sub2::solve();
	}else{
		cout<<"Impossible\n";
	}
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	int t;cin>>c>>t;
	while(t--) clear(),solve();
	return 0;
}
/*

*/

