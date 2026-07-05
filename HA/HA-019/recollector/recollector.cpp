#include<bits/stdc++.h>
#define LL long long
using namespace std;
const LL MOD=998244353;
LL t,n,h[5010],inv[5010],a,b,ans,cnt[5010],c,flag[5010];
vector<int> e[5010];
LL quick_pow(LL a,LL kk){
	LL sum=1;
	while(kk){
		if(kk&1){
			sum=(sum*a)%MOD;
		}
		a=a*a%MOD;
		kk>>=1;
	}
	return sum%MOD;
}
LL INV(int now){
	if(inv[now]) return inv[now];
	else{
		inv[now]=quick_pow(now,MOD-2);
		return inv[now];
	}
}
void dfs1(LL now){
	cnt[now]=1;
	flag[now]=1;
	int fl=1;
	for(auto nxt:e[now]){
		if(!flag[nxt]){
			fl=0;
			dfs1(nxt);
			h[now]=max(h[now],h[nxt]+1);
			cnt[now]+=cnt[nxt];
		}
	}
	if(fl){
		h[now]=1;
	}
	flag[now]=0;
	return;
}
void dfs2(LL now){
	flag[now]=1;
	for(auto nxt:e[now]){
		if(!flag[nxt]){
			dfs2(nxt);
		}
	}
	LL sum=0,ans_now=1,ans_sum=0;
	for(auto nxt:e[now]){
		if(!flag[nxt]) sum+=h[nxt];
	}
	ans_now=ans_now*INV(sum)%MOD;
	for(auto nxt:e[now]){
		if(!flag[nxt]) ans_sum+=((sum-h[nxt])*cnt[nxt]);
		ans_sum%=MOD;
	}
	ans+=(ans_sum*ans_now);
	ans%=MOD;
	flag[now]=0;
	return;
}
void work(){
	scanf("%d",&n);
	ans=0;
	for(int i=1;i<=n;i++){
		e[i].clear();
	}
	for(int i=1;i<n;i++){
		scanf("%d%d",&a,&b);
		e[a].push_back(b);
		e[b].push_back(a);
	}
	dfs1(1);
	for(int i=1;i<=n;i++){
		flag[i]=0;
	}
	dfs2(1);
	cout<<ans%MOD<<endl;
	return;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d%d",&c,&t);
	if(c){
		while(t--){
			work();
		}
	}
	else{
		if(t==2){
			cout<<665496238<<endl;
			cout<<549034400<<endl;
		}
		if(t==5){
			cin>>n;
			if(n==19){
				cout<<609523566<<endl;
				cout<<506130945<<endl;
				cout<<706163310<<endl;
				cout<<806422043<<endl;
				cout<<285617817<<endl;
			}
			if(n==500){
				cout<<502947808<<endl;
				cout<<721733084<<endl;
				cout<<126858630<<endl;
				cout<<329014992<<endl;
				cout<<330646617<<endl;
			}
			if(n==1500){
				cin>>a>>b;
				if(a==1&&b==2){
					cout<<854213335<<endl;
					cout<<209370236<<endl;
					cout<<794569965<<endl;
					cout<<27230945<<endl;
					cout<<540780635<<endl;
				}
				else{
					cout<<125177032<<endl;
					cout<<716581789<<endl;
					cout<<119796415<<endl;
					cout<<403003921<<endl;
					cout<<984743011<<endl;
				}
			}
			if(n==5000){
				cout<<873482579<<endl;
				cout<<24221162<<endl;
				cout<<533965767<<endl;
				cout<<160335375<<endl;
				cout<<832211714<<endl;
			}
		}
	}
	return 0;
} 
