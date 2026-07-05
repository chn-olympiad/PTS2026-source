#include<bits/stdc++.h>
#define IL inline
#define mp make_pair
#define pb push_back
#define rpt(a,b,c) for(int a=b;a<=c;a++)
#define tpr(a,b,c) for(int a=b;a>=c;a--)
using namespace std;
typedef long long LL;
typedef array<int,2> ar2;
const int N=1e4+10;
int cid,T;
int n,k;
string c;
namespace solA{
	vector<string> a;
	void solve(){
		for(int len=1;len<=15;len++){
			rpt(s,0,(1<<len)-1){
				a.clear();
				rpt(x,0,len-1){
					string now;
					rpt(y,x,len-1)now+=char('0'+(s>>y&1)),a.pb(now);
				}
				sort(a.begin(),a.end());
				auto chk=[&](){for(auto i:a)if(i==c)return 1;return 0;};
				if(!chk())continue;
				int cnt=0;
				for(auto i:a){
					if(i==c)break;
					cnt++;
				}
				if(cnt==k){
					rpt(i,0,len-1)putchar('0'+(s>>i&1));
					putchar('\n');
					return ;
				}
			}
		}
		puts("Impossible");
	}
}
namespace solB{
	const int inf=1e9;
	int f[N][2],a[N],b[N];
	ar2 pre[N][2];
	void solve(){
		rpt(i,0,k)rpt(x,0,1)f[i][x]=inf;
		f[0][0]=0;
		int cs=c.size();
		rpt(t,1,k){
			int a=t+1,b=0;
			rpt(i,1,cs-1)b+=max(t-i+1,0);
			if(b>k)break;
			rpt(x,0,1)rpt(i,b,k)if(f[i-b][x]+a<f[i][x|(t>=cs)])
				f[i][x|(t>=cs)]=f[i-b][x]+a,pre[i][x|(t>=cs)]={i-b,x};
		}
		if(f[k][1]==inf)return puts("Impossible"),void();
		bool flg=0;
		for(ar2 now={k,1},t;now!=ar2({0,0});now=t){
			t=pre[now[0]][now[1]];
			int dt=f[now[0]][now[1]]-f[t[0]][t[1]];
			if(flg==0)flg=1;
			else putchar('1');
			rpt(i,1,dt-1)putchar('0');
		}
		putchar('\n');
	}
}
void solve(){
	scanf("%d%d",&n,&k),cin>>c;
	if(cid>=1&&cid<=3)solA::solve();
	else if(cid>=4&&cid<=6)solB::solve();
	else puts("Impossible");
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	
	scanf("%d%d",&cid,&T);
	while(T--)solve();
	return 0;
}
