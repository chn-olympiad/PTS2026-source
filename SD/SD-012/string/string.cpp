#include<bits/stdc++.h>
#define ll long long 
#define iter set<pair<ll,ll>>::iterator
using namespace std;
ll c,T,n,k;
string s,ans;
bool check(string t){
	if(t.find(s)==-1)return false;
	ll l=t.size(),cnt=0;
	for(ll len=1;len<=l;len++){
		for(ll i=0;i+len-1<l;i++){
			string g=t.substr(i,len);
			if(g<s)cnt++;
		}
	}
	return cnt==k;
}
bool dfs(string t){
	if(t.size()>15)return false;
	if(check(t)){
		ans=t;
		return true;
	}
	if(dfs(t+'0'))return true;
	if(dfs(t+'1'))return true;
	return false;
}
void solve(){
	scanf("%lld%lld",&n,&k);
	cin>>s;
	if(s=="0"){
		if(k)printf("Impossible\n");
		else cout<<s<<endl;
		return;
	}
	if(c<=3){
		bool f=dfs("");
		if(f==false)printf("Impossible\n");
		else cout<<ans<<endl;
	}
	else if(c<=6){
		ll now=n*(n-1)/2;
		if(now>k){
			printf("Impossible\n");
			return;
		}
		ll rest=k-now;
		if(rest%(n-1)==0){
			ll cnt=rest/(n-1);
		    cout<<s;
		    for(ll i=1;i<=cnt;i++){
		    	printf("0");
	    	}
	    	printf("\n");
			return;	
		} 
		ll tot=rest/(n-1);
		ll mi=2e15,id=-1;
		for(ll i=tot;i>=0;i--){
			ll num=rest-i*(n-1);
			set<pair<ll,ll>>st;
			for(ll j=n-1;j>=1;j--){
				ll g=j*(j+1)/2;
				if(num>=g)st.insert(make_pair(j,num/g)),num-=(num/g)*g;
			}
			if(num==0){
				ll sum=(ll)s.size()+i;
                for(iter it=st.begin();it!=st.end();++it){
                	pair<ll,ll>p=*it;
                	sum+=p.second*(p.first+1);
				}
				if(sum<mi)mi=sum,id=i;
			}
		}
		if(id==-1)printf("Impossible\n");
		else{
			ll num=rest-id*(n-1);
			set<pair<ll,ll>>st;
			for(ll j=n-1;j>=1;j--){
				ll g=j*(j+1)/2;
				if(num>=g)st.insert(make_pair(j,num/g)),num-=(num/g)*g;
			}	
			cout<<s;
			for(ll j=1;j<=id;j++)printf("0");
			for(iter it=st.begin();it!=st.end();++it){
				pair<ll,ll>p=*it;
				for(ll l=1;l<=p.second;l++){
					printf("1");
					for(ll v=1;v<=p.first;v++){
						printf("0");
					}
				}
			}
			printf("\n");			
		}
		return;
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%lld%lld",&c,&T);
	while(T--)solve();
	return 0;
}
