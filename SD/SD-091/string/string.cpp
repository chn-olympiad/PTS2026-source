#include<bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define pll pair<ll,ll>
#define pli pair<ll,int>
#define pil pair<int,ll>
#define ull unsigned long long
#define Ckmax(x,y) x=max((x),(y))
#define Ckmin(x,y) x=min((x),(y))
using namespace std;
const int N=205;
const int IINF=0x3f3f3f3f;
const ll LINF=0x3f3f3f3f3f3f3f3fll;

inline void FileIO(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
}

template<typename Type>
inline void read(Type &res){
	Type x=0,f=1;
	char c=getchar();
	while(!isdigit(c)){
		if(c=='-') f=-1;
		c=getchar();
	}
	while(isdigit(c)){
		x=(x<<3)+(x<<1)+(c^48);
		c=getchar();
	}
	res=x*f;
}

int TID,T;
int n,k;
char a[N];

namespace Subtask1{
	string ans;
	char b[24];
	int len[24];
	
	void Calc(int lim){
//		printf("B: "); for(int i=1;i<=lim;i++) putchar(b[i]); puts("");
		int cnt=0; bool flg=0;
		for(int i=1;i<=lim;i++){
			len[i]=0;
			while(len[i]<n&&i+len[i]<=lim&&b[i+len[i]]==a[len[i]+1]) ++len[i];
			if(len[i]==n) flg=1;
			if(len[i]==n) cnt+=len[i]-1;
			else if(i+len[i]<=lim&&b[i+len[i]]>a[len[i]+1]) cnt+=len[i]; 
			else cnt+=lim-i+1;
		}
//		printf("Len: "); for(int i=1;i<=lim;i++) printf("%d ",len[i]); puts("");
//		printf("Cnt=%d,Flg=%d\n",cnt,flg);
		if(flg==1&&cnt==k){
			ans="";
			for(int i=1;i<=lim;i++) ans+=b[i];
		}
	}
	
	void dfs(int x,int lim){
		if(x>lim) return Calc(lim);
		b[x]='0'; dfs(x+1,lim);
		b[x]='1'; dfs(x+1,lim); 
	}
	
	void Solve(){
		ans="";
//		b[1]='0',b[2]='0',b[3]='1',b[4]='1',b[5]='0',b[6]='0';
//		Calc(6); return;
		for(int i=n;i<=15;i++){
			dfs(1,i);
			if(ans!="") break;
		}
		if(ans=="") puts("Impossible");
		else cout<<ans<<endl;
	}
}

namespace Subtask2{
	int f[2005][2],val[2005];
	pii pre[2005][2];
	string ans;
	
	void Solve(){
		memset(f,0x3f,sizeof(f));
		memset(pre,0,sizeof(pre));
		f[0][0]=0;
		for(int i=1;i<=k;i++) val[i]=val[i-1]+min(n-1,i);
		for(int i=1;i<=k;i++){
			for(int j=1;val[j]<=i;++j){
				for(int k=0;k<=1;k++){
					int v=f[i-val[j]][k]+j+1;
					if(v<f[i][k|(j>=n)]){
						f[i][k|(j>=n)]=v;
						pre[i][k|(j>=n)]={j,k};
					}
				}
			}
		}		
		if(f[k][1]<1e9){
			int x=k,y=1;
			ans="";
			while(x){
				for(int p=1;p<=pre[x][y].first;p++) ans+='0';
				ans+='1';
				int tx=x-val[pre[x][y].first],ty=pre[x][y].second;
				x=tx,y=ty;
			}
			ans.pop_back();
			for(auto i:ans) putchar(i);
			puts(""); 
		}
		else puts("Impossible");
	}
}

void Solve(){
	read(n),read(k);
	scanf("%s",a+1);
	if(TID<=3) Subtask1::Solve();
	else if(TID<=6) Subtask2::Solve();
}

signed main(){
	FileIO();
	read(TID),read(T);
	while(T--) Solve();
	return 0;
}

/*
0 5
7 2000
0000000
46 964
0000000000000000000000000000000000000000000000
6 2000
000000
47 296
00000000000000000000000000000000000000000000000
46 459
0000000000000000000000000000000000000000000000


01000010000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000
000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000
*/

