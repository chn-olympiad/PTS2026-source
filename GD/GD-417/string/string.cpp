#include<bits/stdc++.h>
#define ll long long
using namespace std;
ll cases,q;

void subtaskA()
{
	ll n,k;
	string s;
	cin>>n>>k;
	cin>>s;s='#'+s;
	for(ll clen=n;clen<=15;clen++)
	{
		for(ll j=0;j<(1<<clen);j++)
		{
			ll tj=j,fj=0;
			string t="";
			while(fj<clen){t=t+char('0'+(tj&1)),tj=(tj>>1),fj++;}
			t='#'+t;
			
			bool is_zc=false;
			ll cnt=0;
			for(ll left=1;left<=clen;left++)
			{
				for(ll ri_s=left,ri_t=1;ri_s<=clen&&ri_t<=n;ri_s++,ri_t++)
				{
					if(s[ri_t]<t[ri_s])break;
					else if(s[ri_t]>t[ri_s]){cnt+=clen-ri_s+1;/*cout<<"PO "<<left<<' '<<ri_s<<'\n';*/break;}
					else if(ri_t==n)is_zc=true;
					else cnt++/*,cout<<"CO "<<left<<' '<<ri_s<<'\n'*/;
				}
			}
			//cout<<t<<' '<<cnt<<'\n';
			//if(t=="#10")cout<<111111111;
			//t.erase(0,1);
			if(is_zc&&(cnt==k))
			{
				t.erase(0,1);
				cout<<t<<'\n';
				return;
			}
		}
	}
	cout<<"Impossible\n";
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>cases>>q;
	while(q--)
	{
		if(cases<=3)subtaskA();
	}
	
	return 0;
}
