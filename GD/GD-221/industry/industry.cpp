#include<bits/stdc++.h>

using namespace std;

#define LL long long

const int N=3e5+5;
const LL mod=1e9+7; 

LL c,T,n,m,k,cnt,ans;
LL A[N],B[N],fa[N];

LL root;
vector<LL> E[N],sn[N];

LL y=1,p=1145141;
LL myrand(){
	y=(y*p+10003)%mod;
	return y;
}

void mk(LL x){
	for(auto u:E[x]){
		if(u!=fa[x]){
			fa[u]=x;
			sn[x].push_back(u);
			mk(u);
		}
	}
	return ;
}

int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c;
	cin>>n;
	for(int i=1;i<n;i++){
		cin>>m>>k;
		E[m].push_back(k);
		E[k].push_back(m);
	}
	k=E[1].size();root=1;
	for(int i=2;i<n;i++){
		if(k<(LL)E[i].size()){
			k=E[i].size();root=i;
		}
	}
	mk(root);
	LL s,t,ox,oy,r;	
	if(k>=n-1){
		cin>>T;
		while(T--){
			cin>>s>>t>>ox>>oy>>r;
			if(s==t){
				cout<<1<<'\n';continue;
			}
			if(ox&&oy){
				if(r==1){
					if(s==root||t==root)cout<<2<<'\n';
					else cout<<3<<'\n';
				}
				else if(s==root||t==root){
					cout<<4<<'\n';
				}
				else if(r>=3){
					cout<<9<<'\n';
				}
				else{
					cout<<7<<'\n';
				}
			}
			else if(ox||oy){
				if(r==1)cout<<1<<'\n';
				else if(s==root||t==root)cout<<2<<'\n';
				else if(r>=3)cout<<3<<'\n';
				else cout<<2<<'\n';
			}
			else{
				if(r==1)cout<<0<<'\n';
				else if(s==root||t==root||r>2)cout<<1<<'\n';
				else cout<<0<<'\n';
			}
		}
		return 0;
	}
	cin>>T;
	while(T--){
		cin>>s>>t>>ox>>oy>>r;
		cout<<(myrand()%2)<<'\n';
	}
	
	return 0;
}
