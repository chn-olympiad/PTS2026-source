#include <bits/stdc++.h>
using namespace std;
int t,n,k,pre[205][3005][80][2],nxt[205],kmp[205][2],sc[205][2],mc[205][2];
string s,ans;
queue<int> q;
inline int hsh(int s,int k,int cnt,int op){
	return s<<20|k<<8|cnt<<1|op;
}
void dfs(int x){
//	cerr<<x<<endl;
	if(!x) return ;
	int s=(x>>20),v=(x>>8)&4095,cnt=(x>>1)&127,op=x&1;
	x=pre[s][v][cnt][op]; 
	char c=(x&1)+'0';
	ans+=c,dfs(x>>1);
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	cin>>n>>t;
	while(t--){
		cin>>n>>k>>s,ans="";
		string ss=s;
		s="@"+s,memset(pre,-1,sizeof(pre));
		for(int i=2;i<=n;i++){
			nxt[i]=nxt[i-1];
			while(nxt[i]&&s[i]!=s[nxt[i]+1]) nxt[i]=nxt[nxt[i]];
			nxt[i]+=(s[i]==s[nxt[i]+1]);
		}
		for(int i=0;i<=n;i++)
			for(int j=0;j<2;j++){
				int v=i;
				while(v==n||(v&&s[v+1]!=j+'0')) v=nxt[v];
				if(s[v+1]==j+'0') kmp[i][j]=v+1;
				else kmp[i][j]=0;
				int nc=(j+'0'<s[1]),tt=(j+'0'==s[1]);
				for(int k=1;k<=i;k++){
					if(s.substr(1,i-k+1)!=s.substr(k,i-k+1)) continue;
					nc+=(i-k+2<=n&&j+'0'<s[i-k+2]),tt+=(i-k+2<=n&&j+'0'==s[i-k+2]);
				}
				sc[i][j]=nc,mc[i][j]=tt;
//				cout<<i<<' '<<j<<' '<<nc<<' '<<tt<<'\n';
			}
		while(q.size()) q.pop();
		q.push(hsh(0,0,0,0));
		while(q.size()){
			int x=q.front();q.pop();
			int s=(x>>20),v=(x>>8)&4095,cnt=(x>>1)&127,op=x&1;
//			cerr<<s<<' '<<v<<' '<<cnt<<' '<<op<<' '<<hsh(s,v,cnt,op)<<' '<<x<<endl;
			if(op&&v==k){
				dfs(x);
				break;
			}
			for(int i=0;i<2;i++){
				int ns=kmp[s][i],nc=cnt+sc[s][i],nv=v+nc+mc[s][i]-(ns==n),np=op||ns==n;
//				cerr<<i<<' '<<ns<<' '<<nc<<' '<<nv<<' '<<np<<endl;
				if(nv<=k&&pre[ns][nv][nc][np]<0) 
					q.push(hsh(ns,nv,nc,np)),pre[ns][nv][nc][np]=x*2+i;
			}
		}
		if(ans.size()==0) cout<<"Impossible\n";
		else reverse(ans.begin(),ans.end()),cout<<ans<<'\n';
	}
	return 0;
}
/*
0 1
1 1
1
*/
