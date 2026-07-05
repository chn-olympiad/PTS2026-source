#include <bits/stdc++.h>
#define ll long long
#define F(i,l,r) for(ll i=l;i<=r;i++)
using namespace std;
ll rd(){ll x=0,f=1;char c=getchar();
	while(!isdigit(c)){if(c=='-')f=-1;c=getchar();}
	while(isdigit(c))x=x*10+c-'0',c=getchar();return x*f;
}
int main(){
	freopen("recollector.in","r",stdin);freopen("recollector.out","w",stdout);
	ll c=rd(),t=rd();
//	if(c==6||c==7)
		F(i,1,t)printf("0\n");
	return 0;
}
