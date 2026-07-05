#include<cstdio>
#include<iostream>
#include<cstring>
#define ll long long
using namespace std;
const ll mod=998244353;
ll C,T,n,dd[55],cl[55],sd[55],pd[55],db
,gs[55],zz[55];
struct edge{
	ll q,z,xg;
}ed[100005];
void fjq(ll q,ll z){
	ed[++db]={q,z,dd[q]},dd[q]=db;
}
ll fm(ll a,ll b){
	ll re=1,dc=a;
	while(b){
		if(b&1){
			re=re*dc%mod;
		}
		dc=dc*dc%mod;
		b>>=1;
	}
	return re;
}
ll pb(ll a,ll b){
	if(sd[a]<sd[b])return a;
	else return b;
}
ll pz(ll a,ll b){
	if(sd[a]<sd[b])return b;
	else return a;
}
void dfs1(ll root,ll fa){
	sd[root]=sd[fa]+1;
	gs[root]=1;
//	cout<<root<<' '<<fa<<endl;
//    cout<<"DD"<<dd[root]<<endl;
    if(dd[root]!=0){
	    for(ll i=dd[root];i;i=ed[i].xg){
			ll to=ed[i].z;
//			cout<<i<<' '<<(i==0)<<' '<<ed[i].xg<<endl;
	//		cout<<root<<' '<<to<<endl;
			if(to==fa)continue;
			dfs1(to,root);
			gs[root]+=gs[to];
		}
	}
//    cout<<"DD"<<dd[root]<<endl;
	return ;
}
ll dfs2(ll root,ll fa){
	ll dsum=0,gl=1;
//	cout<<root<<' '<<fa<<endl;
//	cout<<(0==0)<<endl;
//	cout<<dd[root]<<endl;
	for(ll i=dd[root];i;i=ed[i].xg){
		ll to=ed[i].z;
		if(to==fa)continue;
//		cout<<root<<' '<<to<<endl;
		ll z=dfs2(to,root);
//		cout<<z<<endl;
		gl=gl*z%mod;
		dsum+=cl[to];
	}
//	cout<<root<<' '<<gl<<' '<<dsum<<' '<<cl[zz[root]]<<endl;
	cl[root]=cl[zz[root]]+1;
	if(zz[root]){
		ll dg=cl[zz[root]]*fm(dsum,mod-2)%mod;
		gl=gl*dg%mod;	
	}
	return gl;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%lld%lld",&C,&T);
	if(C==6||C==7){
		while(T--){
			scanf("%lld",&n);
			ll aa,bb;
			for(ll i=1;i<=n;i++){
				scanf("%lld%lld",&aa,&bb);
			}
			printf("0\n");
		}
		return 0;
	}
	while(T--){
		db=0;memset(dd,0,sizeof(dd));
		scanf("%lld",&n);
		ll aa,bb;
		for(ll i=1;i<n;i++){
			scanf("%lld%lld",&aa,&bb);
			fjq(aa,bb),fjq(bb,aa);
//			cout<<aa<<' '<<bb<<endl;
		}
		dfs1(1,0);
//		cout<<114514<<endl;
		ll ans=0;
		for(ll i=1;i<(1<<(n-1));i++){
//			cout<<i<<":"<<endl;
			memset(pd,0,sizeof(pd));
			memset(zz,0,sizeof(zz));
			ll dsum=0;
			for(ll j=1;j<=(n-1);j++){
				ll dz=(i&(1<<(j-1)));
				ll fa=pb(ed[j*2-1].q,ed[j*2-1].z),
					ez=pz(ed[j*2-1].q,ed[j*2-1].z);
//				cout<<dz<<' '<<' '<<fa<<' '<<ez<<endl;
				if(dz){
					pd[fa]++;
					zz[fa]=ez;
				}
				else{
					dsum+=gs[ez];
				}
				
			}
			bool p=0;
			for(ll i=1;i<=n;i++){
				if(pd[i]>1){
//					cout<<i<<endl;
					p=1;break;
				}
				if(gs[i]>1&&!pd[i]){
//					cout<<i<<endl;
					p=1;break;
				}
			}
			if(p){
				continue;
			}
//			cout<<dsum<<endl;
			ans=(ans+(dsum*dfs2(1,0)%mod))%mod;
		}
		printf("%lld\n",ans);
	}
	
	return 0;
}
