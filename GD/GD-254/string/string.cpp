#include<bits/stdc++.h>
#define int long long
#define rd read()
using namespace std;
inline int read(){
	int x=0,s=1,ch=getchar();
	while((ch<'0'||ch>'9')&&ch!='-')ch=getchar();
	if(ch=='-')s=-1,ch=getchar();
	while(ch>='0'&&ch<='9')x=x*10+(ch^48),ch=getchar();
	return s*x;
}
const int N=5005;
int n,k,c,ct[N],dp[N],fr[N];string s;
vector<int> ans;
inline void sol(){
	n=rd,k=rd,cin>>s;
	if(c<=3){
		for(int i=n;i<=15;++i){
			for(int j=0;j<=i-n;++j){
				int s1=(1<<j)-1,s2=(1<<i-n-j)-1;
				for(int k1=0;k1<=s1;++k1){
					string sl="";
					for(int o=0;o<j;++o)sl+=(k1>>o&1)+48;
					for(int k2=0;k2<=s2;++k2){
						string sr="";
						for(int o=0;o<i-n-j;++o)sr+=(k2>>o&1)+48;
						string nw=sl;int cnt=0;
						nw+=s,nw+=sr;
						for(int l=0;l<nw.size();++l){
							for(int r=l;r<nw.size();++r){
								int p=0;
								for(int q=l;q<=r;++p,++q){
									if(nw[q]<s[p]){++cnt;break;}
									else if(nw[q]>s[p])break;
									if(p==s.size()-1)break;
									if(q==r)++cnt;
								}
							}
						}
						if(cnt==k){
							cout<<nw<<'\n';return;
						}
					}
				}
			}
		}
		cout<<"Impossible\n";
		return;
	}
	if(c<=6){
		ans.clear();memset(ct,0,sizeof(ct)),memset(dp,0x3f,sizeof(dp));
		for(int i=1;i<=5000;++i)
			for(int l=1;l<=i;++l)ct[i]+=min(i,l+n-2)-l+1;
		if(ct[n]>k){cout<<"Impossible\n";return;}
		dp[0]=0;
		for(int i=1;i<=5000;++i)
			for(int j=ct[i];j<=k;++j){
				int v=dp[j-ct[i]]+i+1;
				if(dp[j]>v)dp[j]=v,fr[j]=i;
			}
		for(;k;ans.push_back(fr[k]),k-=ct[fr[k]]);
		for(int i=1;i<=ans[0];++i)cout<<'0';
		for(int i=1;i<ans.size();++i){
			cout<<'1';
			for(int j=1;j<=ans[i];++j)cout<<'0';
		}
		cout<<'\n';
		return;
	}
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	c=rd;int T=rd;
	while(T--)sol();
	return 0;
}
