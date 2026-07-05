#include<bits/stdc++.h>
using namespace std;
const int N=155,M=2005;
struct info{
	int p,s,c;bool tp;
};queue<info> q,qn;
int t0[N],c0[N],t1[N];
int n,cp[N],k;string s;
bool v[N][M][70][2],ch[N][M][70][2];
info pr[N][M][70][2];

void init(){
	for(int i=0;i<=n;i++){
		t0[i]=t1[i]=c0[i]=cp[i]=0;
		for(int j=0;j<=k;j++)
			for(int l=0;l<70;l++)
				for(int r=0;r<2;r++)
					v[i][j][l][r]=ch[i][j][l][r]=0,
					pr[i][j][l][r]={0,0,0,0};
	}while(q.size())q.pop();
	while(qn.size())qn.pop();
}

void solve(){init();
	cin>>n>>k>>s;s=" "+s;bool ok;
	for(int i=0;i<=n;i++){
		for(int j=0;j<=min(i,n-1);j++){ok=1;
			for(int k=1;k<=j;k++)
				if(s[k]!=s[i-j+k]){ok=0;break;}
			if(ok){cp[i]+=(j>0);
				if(s[j+1]=='0')
					t0[i]=max(t0[i],j+1);
				else t1[i]=max(t1[i],j+1),c0[i]++;
			}
		}//cerr<<i<<" "<<cp[i]<<" "<<t0[i]<<" "<<t1[i]<<" "<<c0[i]<<"\n";
	}q.push({0,0,0,0});
	v[0][0][0][0]=1;
	info nw,nx;int ans=1e9;info ed;
	for(int d=0;;d++){
		if(!q.size())break;
		while(q.size()){
			nw=q.front();q.pop();
			//cerr<<d<<" "<<nw.p<<" "<<nw.s<<" "<<nw.c<<" "<<nw.tp<<"\n";
			nx.p=t0[nw.p];
			nx.s=nw.s+nw.c+c0[nw.p]+cp[nx.p];
			nx.c=nw.c+c0[nw.p];nx.tp=nw.tp|(nx.p==n);
			if(nx.s<=k){
				if(nx.s==k){
					if(nx.tp&&ans>d+1)ans=d+1,ed=nx,
						pr[nx.p][nx.s][nx.c][nx.tp]=nw,
						ch[nx.p][nx.s][nx.c][nx.tp]=0;
				}
				else if(!v[nx.p][nx.s][nx.c][nx.tp])
					v[nx.p][nx.s][nx.c][nx.tp]=1,
					pr[nx.p][nx.s][nx.c][nx.tp]=nw,
					ch[nx.p][nx.s][nx.c][nx.tp]=0,qn.push(nx);
			}nx.p=t1[nw.p];
			nx.s=nw.s+nw.c+cp[nx.p];
			nx.c=nw.c;nx.tp=nw.tp|(nx.p==n);
			if(nx.s<=k){
				if(nx.s==k){
					if(nx.tp&&ans>d+1)ans=d+1,ed=nx,
						pr[nx.p][nx.s][nx.c][nx.tp]=nw,
						ch[nx.p][nx.s][nx.c][nx.tp]=1;
				}
				else if(!v[nx.p][nx.s][nx.c][nx.tp])
					v[nx.p][nx.s][nx.c][nx.tp]=1,
					pr[nx.p][nx.s][nx.c][nx.tp]=nw,
					ch[nx.p][nx.s][nx.c][nx.tp]=1,qn.push(nx);
			}
		}swap(q,qn);
	}if(ans==1e9){cout<<"Impossible\n";return;}
	// cerr<<ans<<"\n";
	string anss="";
	for(int i=1;i<=ans;i++){
		// cerr<<ed.p<<" "<<ed.s<<" "<<ed.c<<" "<<ed.tp<<"\n";
		anss+=(ch[ed.p][ed.s][ed.c][ed.tp]?'1':'0');
		ed=pr[ed.p][ed.s][ed.c][ed.tp];
	}reverse(anss.begin(),anss.end());
	cout<<anss<<"\n";
}

int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	int o,T;cin>>o>>T;while(T--)solve();
}