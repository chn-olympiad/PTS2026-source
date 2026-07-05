#include<bits/stdc++.h>
#define int long long
#define mem(a) memset(a,0,sizeof(a))

using namespace std;

const int N=3e3+5;

long long n,k;
string s,t;

void solve1(){
	cin>>n>>k>>s;
	s=" "+s;
	for(int m=1;m<=15;m++){
		for(int w=0;w<(1<<m);w++){
			t=" ";
			for(int i=1;i<=m;i++) t+=(char)((w>>i-1)%2+'0');
			int fl=0;
			int sum=0;
			for(int l=1;l<=m;l++){
				for(int r=l;r<=m;r++){
					if(r-l+1==n){
						int p=1;
						for(int i=l;i<=r;i++) p&=(t[i]==s[i-l+1]);
						fl|=p;
					}
					for(int i=l;i<=max(r,l+n-1);i++){
						if(n<i-l+1) break;
						if(r-l+1<i-l+1){
							sum++;
							break;
						}
						if(s[i-l+1]!=t[i]){
							sum+=(t[i]<s[i-l+1]);
							break; 
						}
					}
				}
			}
			if(sum==k&&fl){
				for(int i=1;i<=m;i++) cout<<t[i];
				cout<<"\n";
				return;
			}
		}
	}
	cout<<"Impossible\n";
}

int f[N],fro[N],g[N];
priority_queue<pair<int,int>> p;

void clean(){
	mem(f);
	mem(fro);
	mem(g);
//	for(int i=0;i<=k+2;i++) f[i]=fro[i]=g[i]=0;
	s=t="";
	n=k=0;
	
}

int ask(int m){
	int d=min(n-1,m);
	return d*m-(d+1)*d/2+d;
}

void solve2(){
	cin>>n>>k>>s;
	if(n==1){
		cout<<"Impossible\n";
		return;
	}
	for(int i=0;i<=k;i++) f[i]=1e9;
	int m=0;
	for(int i=1;i<=k;i++){
		g[i]=ask(i);
		if(g[i]>k) break;
		if(i>=n) f[g[i]]=i,p.push({-f[g[i]],g[i]}),fro[g[i]]=i;
		m=i;
//		cout<<g[i]<<" ";
	}
//	cout<<"\n";
	while(!p.empty()){
		int o=p.top().second;
		p.pop();
		for(int i=1;i<=m;i++) if(o+g[i]<=k){
			int l=f[o]+i+1;
			if(f[o+g[i]]>l) f[o+g[i]]=l,fro[o+g[i]]=i,p.push({-l,o+g[i]});
		}
	}
//	cout<<g[10]<<"dddddd\n";
//	return;
	if(f[k]==1e9) cout<<"Impossible\n";
	else{
		int o=k,fl=0;
		while(o){
			if(fl) cout<<1;
			fl=1;
			for(int i=1;i<=fro[o];i++) cout<<0;
//			cout<<fro[o]<<" "<<o<<"ggg\n";
			o-=g[fro[o]];
		}
		cout<<"\n";
	} 
}

signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int c,t;
	cin>>c>>t;
	while(t--){
		if(c<=3) solve1();
		else if(c<=6) solve2();
		clean(); 
	}
	return 0;
} 



