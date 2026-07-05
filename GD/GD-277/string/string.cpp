#include<bits/stdc++.h>
#define ll long long
using namespace std;
const ll mod=998244353;
ll c,t,n,m,x,i,j;
string s,f[50005],ff[205];
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
	cin>>c>>t;
	for(i=1;i<=200;i++) ff[i]=ff[i-1]+"0";
	while(t--)
	{
		cin>>n>>m>>s;
		if(s=="0"&&m!=0)
		{
			cout<<"Impossible\n";
			continue;
		}
		if(c>=4&&c<=6)
		{
			if(m*2<(n+2)*(n-1))
			{
				cout<<"Impossible\n";
				continue;
			}
			m=m-(n+2)*(n-1)/2;
			for(i=1;i<=n*n/2;i++) f[i]=ff[200];
			for(i=1;i<=n*n/2;i++) for(j=1;j<=n-1;j++)
			{
				if((1+j)*j/2>i) break;
				if(f[i-(1+j)*j/2].size()+1+j<f[i].size())
				f[i]=f[i-(1+j)*j/2]+"1"+ff[j];
			}
			for(i=n-1;i<=n*n/2;i++) if(f[i-n+1].size()+1<f[i].size()) f[i]="0"+f[i-n+1];
			while(m>n*n/2)
			{
				s+="0";
				m=m-n+1;
			}
			s+=f[m];
			cout<<s<<"\n";
		}
	}
	return 0;
}
