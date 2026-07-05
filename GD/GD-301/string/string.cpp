#include<bits/stdc++.h>
using namespace std;
int c,t,n,k,ok;
string s,s2,an;
int f(int x)
{
	if(x>=n) return (((x-n+2)+x)*(n-1))/2;
	return (1+x)*x/2;
}
void dg(int x,int len)
{
	if(ok) return;
	if(x==len+1)
	{
		int flag=0;
		for(int i=0;i<len;i++){
			string s3="";
			for(int j=i;j<len;j++){
				s3+=s2[j];
				if(s3==s){flag=1;break;}
			}
			if(flag) break;
		}
		if(!flag) return;
		int sum=0;
		for(int i=0;i<len;i++){
			string s3="";
			for(int j=i;j<len;j++){
				s3+=s2[j];
				if(s3<s) sum++;
			}
		}
		if(sum==k) ok=1,an=s2;
		return;
	}
	string p=s2;
	s2+='0';dg(x+1,len);
	s2=p;
	s2+='1';dg(x+1,len);
	s2=p;
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr); 
	cin>>c>>t;
	while(t--)
	{
		cin>>n>>k>>s;
		if(c<=3)
		{
			s2="";
			ok=0;
			for(int i=n;i<=15;i++) dg(1,i);
			if(ok) cout<<an<<endl;
			else cout<<"Impossible"<<endl;
			continue;
		}
		if(4<=c&&c<=6)
		{
			if(k<f(n)) cout<<"Impossible"<<endl;
			else{
				string ans;
				int x=k;
				while(x)
				{
					cout<<x<<endl;
					int ji=0;
					for(int i=1;i<=1000;i++){
						if(f(i)<=x) ans+='0';
						else{ji=i-1;break;}
					}
					x-=f(ji);
					if(x) ans+='1';
				}
				cout<<ans<<endl;
				continue;
			}
		}
	}
	return 0;
}
