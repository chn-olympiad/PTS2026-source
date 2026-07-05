#include<iostream>
using namespace std;
int t,n,k;
string s;
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>t>>t;
	while(t--)
	{
		bool flag=0,flag2=0;
		cin>>n>>k>>s;
		if((1+n)*n/2-1>k){cout<<"Impossible\n";continue;}
		if((1+n)*n/2-1==k){cout<<s<<"\n";continue;}
		for(int i=0;i<s.length();i++)
		{
			if(s[i]=='1'){flag=1;}
			if(s[i]=='0'){flag2=1;}
		}
		if(!flag)
		{
			if(n==1){cout<<"Impossible\n";continue;}
			k-=(1+n)*n/2-1;
			string s1="",s2="";
			while(k>=n-1)
			{
				k-=n-1;
				s2+='0';
			}
			int shang=888;
			while(k>0)
			{
				int wow;
				if(shang>=n-2){wow=n-2;}
				else{wow=shang;}
				if(k<wow){break;}
				k-=wow;
				s1+='1';
				int ge=0;
				while(1)
				{
					if(ge>=n-2){wow=n-1;}
					else{wow=ge+1;}
					if(k<wow){break;}
					ge++;
					k-=wow;
					s1+='0';
				}
				shang=ge;
			}
			if(k>0){cout<<"Impossible\n";}
			else {cout<<s2+s+s1<<"\n";}
			continue;
		}
		else{cout<"Impossible\n";}
	}
	return 0;
}
