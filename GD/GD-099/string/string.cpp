#include<bits/stdc++.h>
#define N 3007

using namespace std;

int n,k,m=10;
char s[N],t[N];
map<int,int> mp;

int f[N],g[N],pre[N];
void solve(){
	for(int i=1;i<=3000;i++){
		f[i]=0;
		for(int j=1;j<=min(i,n-1);j++) f[i]+=i-j+1;
	}
	g[0]=-1;
	for(int i=1;i<=k;i++){
		g[i]=1e9;
		for(int j=1;j<=3000&&f[j]<=i;j++) if(g[i-f[j]]+j+1<g[i]) g[i]=g[i-f[j]]+j+1,pre[i]=j;
	}
	int mn=1e9,id=0;
	for(int i=n;i<=3000&&f[i]<=k;i++) if(g[k-f[i]]<mn) mn=g[k-f[i]],id=i;
	if(mn==1e9) return puts("Impossible"),void();
	k-=f[id];
	for(int i=1;i<=id;i++) putchar('0');
	while(k){
		putchar('1');
		for(int i=1;i<=pre[k];i++) putchar('0');
		k-=f[pre[k]];
	}
	puts("");
}

void mian(){
	scanf("%d%d%s",&n,&k,s+1);
	int _=1;
	while(_<=n&&s[_]=='0') _++;
	if(_>n) return solve();
	int sum=0,cnt0=0;vector<int> pos1;
	for(int i=1;i<=n;i++){
		int flg=0;
		for(int j=1;j<=n-i+1;j++){
			if(s[i+j-1]>s[j]) {flg=-1;break;}
			if(s[i+j-1]<s[j]||j<n) sum++;
			if(s[i+j-1]<s[j]) {flg=1,sum+=n-i+1-j;break;}
		}
		if(flg==1) cnt0++;
		else if(!flg) pos1.push_back(i);
	}
	int ans=1e9;vector<char> str;
	for(int r=0;r<=m;r++){
		mp.clear();
		for(int w=0;w<1<<r;w++){
			for(int i=1;i<=r;i++) s[n+i]=(w>>i-1&1)+'0';
			int cnt=sum+cnt0*r;
			for(int i:pos1){
				for(int j=n-i+2;j<=min(n+r-i+1,n);j++){
					if(s[i+j-1]>s[j]) break;
					if(s[i+j-1]<s[j]||j<n) cnt++;
					if(s[i+j-1]<s[j]) {cnt+=n+r-i+1-j;break;}
				}
			}
			for(int i=n+1;i<=n+r;i++){
				for(int j=1;j<=min(n+r-i+1,n);j++){
					if(s[i+j-1]>s[j]) break;
					if(s[i+j-1]<s[j]||j<n) cnt++;
					if(s[i+j-1]<s[j]) {cnt+=n+r-i+1-j;break;}
				}
			}
			mp[cnt]=w;
		}
		for(int l=0;l<=m;l++){
			if(n+l+r>=ans) break;
			for(int w=0;w<1<<l;w++){
				for(int i=1;i<=l;i++) t[i]=(w>>i-1&1)+'0';
				for(int i=1;i<=n;i++) t[i+l]=s[i];
				int cnt=0;
				for(int i=1;i<=l;i++){
					for(int j=1;j<=n;j++){
						if(t[i+j-1]>s[j]) break;
						if(t[i+j-1]<s[j]||j<n) cnt++;
						if(t[i+j-1]<s[j]) {cnt+=n+l+r-i+1-j;break;}
					}
				}
				int ps=1,pt=1;
				while(s[ps]=='0'&&ps<=n) ps++;
				while(t[pt]=='0'&&pt<=n) pt++;
				auto work=[&](int x){
					if(mp.find(k-cnt)!=mp.end()){
						ans=n+l+r+x;
						str.clear();
						for(int i=1;i<=x;i++) str.push_back('0');
						for(int i=1;i<=n+l;i++) str.push_back(t[i]);
						int w=mp[k-cnt];
						for(int i=1;i<=r;i++) str.push_back((w>>i-1&1)+'0');
					}
				};
				work(0);
				int i=1;
				while(n+l+r+i<ans&&cnt<k){
					if(i>n) cnt+=n+l+r+i;
					else if(pt+i>ps) cnt+=n+l+r+i;
					else if(pt+i<ps) cnt+=pt+i-1;
					else{
						for(int j=1;j<=n;j++){
							char c=j<=i?'0':t[j-i];
							if(c>s[j]) break;
							if(c<s[j]||j<n) cnt++;
							if(c<s[j]) {cnt+=n+l+r+i-j;break;}
						}
					}
					work(i),i++;
				}
			}
			for(int w=0;w<1<<l;w++){
				for(int d=0;d<=n;d++) if(n+l+r+d<ans){
					for(int i=1;i<=l;i++) t[i]=(w>>i-1&1)+'0';
					for(int i=1;i<=d;i++) t[i+l]='0';
					for(int i=1;i<=n;i++) t[i+l+d]=s[i];
					int cnt=0,tmp=0;
					for(int i=1;i<=l+d;i++){
						for(int j=1;j<=n;j++){
							if(t[i+j-1]>s[j]) break;
							if(t[i+j-1]<s[j]||j<n) cnt++;
							if(t[i+j-1]<s[j]) {cnt+=n+l+r+d-i+1-j,tmp+=i<=l;break;}
						}
					}
					auto work=[&](int x){
						if(mp.find(k-cnt)!=mp.end()){
							ans=n+l+r+x;
							str.clear();
							for(int i=1;i<=l;i++) str.push_back((w>>i-1&1)+'0');
							for(int i=1;i<=x;i++) str.push_back('0');
							for(int i=1;i<=n;i++) str.push_back(s[i]);
							int s=mp[k-cnt];
							for(int i=1;i<=r;i++) str.push_back((s>>i-1&1)+'0');
						}
					};
					work(d);
					if(d==n){
						d++;
						while(n+l+r+d<ans&&cnt<k){
							cnt+=d+n+r+tmp;
							work(d),d++;
						}
					}
				}
			}
		}
	}
	if(ans==1e9) puts("Impossible");
	else {for(char c:str) putchar(c);puts("");}
}

int main()
{
	freopen("string.in","r",stdin),freopen("string.out","w",stdout);
	int T;scanf("%*d%d",&T);
	while(T--) mian();
	return 0;
}
