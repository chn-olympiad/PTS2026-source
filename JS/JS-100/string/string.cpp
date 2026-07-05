#include<bits/stdc++.h>
using namespace std;
int _c,T,n,k,tsize;
string s;
bool isAllOne(string &s)
{
	for(int i=0;i<(int)s.size();i++)
	{
		if(s[i]=='0')
		{
			return false;
		}
	}
	return true;
}
bool isAllZero(string &s)
{
	for(int i=0;i<(int)s.size();i++)
	{
		if(s[i]=='1')
		{
			return false;
		}
	}
	return true;
}
bool isMoka(string &t)
{
	bool flag=0;
	for(int l=0;l<(int)t.size();l++)
	{
		int r=l;
		for(;r<min(l+(int)s.size(),(int)t.size());r++)
		{
			if(t[r]!=s[r-l])
			{
				r--;
				break;
			}
		}
		if(r==l+(int)s.size())
		{
			flag=1;
			break;
		}
	}
	if(!flag)
	{
		return false;
	}
	int cnt=(int)t.size()*((int)t.size()+1)/2;
	for(int l=0;l<(int)t.size()-(int)s.size()+1;l++)
	{
		int r=l;
		bool flag=1;
		for(;r<min(l+(int)s.size(),(int)t.size());r++)
		{
			if(t[r]>s[r-l])
			{
				r++;
				break;
			}
			if(t[r]<s[r-l])
			{
				flag=0;
				break;
			}
			
		}
		//cout<<l<<' '<<r<<endl;
		if(flag==1)
		{
			cnt-=((int)t.size()-r+1);
			//cout<<(int(t.size()))-r+1<<endl;
		}
	}
	//cout<<t<<' '<<cnt<<endl;
	return cnt==k;
}
string baoLi(string &s)
{
	for(tsize=(int)s.size();tsize<=15;tsize++)
	{
		for(int i=0;i<(1<<tsize);i++)
		{
			string t="";
			for(int j=0;j<tsize;j++)
			{
				if(i>>j&1)
				{
					t.push_back('1');
				}
				else
				{
					t.push_back('0');
				}
			}
			if(isMoka(t))
			{
				return t;
			}
		}
	}
	return "Impossible";
}
int cntTryAllOne(int pos,int sz)
{
	int c=sz-pos-(int)s.size()+1;
	if(c<0)
	{
		return 0;
	}
	return c*(c+1)/2;
}
void fullOne(int l,int r,string &t)
{
	for(int i=l;i<=r;i++)
	{
		t[i]='1';
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>_c>>T;
	for(int _=1;_<=T;_++)
	{
		cin>>n>>k;
		cin>>s;
		/*if(isAllOne(s))
		{
			string t="";
			for(tsize=1;tsize<=80;tsize++)
			{
				if(tsize*(tsize+1)/2>=k)
				{
					break;
				}
			}
			if(tsize<(int)s.size())
			{
				cout<<"Impossible\n";
				continue;
			}
			int l=tsize*(tsize+1)/2-k;
			for(int i=0;i<tsize;i++)
			{
				t.push_back('0');
			}
			
			int alreadyFullT=-1;//zuiHou0deWeiZhi
			while(l>0&&alreadyFullT<tsize)
			{
				int choice=alreadyFullT+1;
				while(cntTryAllOne(choice,tsize)>=l)
				{
					choice++;
				}
				choice--;
				choice=choice+(int)s.size()-1;
				int tryFull=choice;
				int cnt=0;
				for(;tryFull<tsize;tryFull++)
				{
					cnt
				}
			}
			cout<<t<<endl;
		}
		else if(isAllZero(s))
		{
			
		}
		else
		{*/
			cout<<baoLi(s)<<endl;
		//}
	}
	return 0;
}
