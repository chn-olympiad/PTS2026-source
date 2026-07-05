#include<iostream>
#include<queue>
using namespace std;
bool c=0;
int d,t,n,k;
string jq(string s,int q,int z)
{
	string a="";
	for(int i=q;i<=z;i++)
	{
		a+=s[i];
	}
	return a;
}
void bfs(string s)
{
	queue<string> qp;
	qp.push(s);
	while(qp.size())
	{
		string a=qp.front();
		qp.pop();
		if(a.size()>15)
		{
			continue;
		}
		int ge=0;
		for(int i=0;i<a.size();i++)
		{
			for(int j=i;j<a.size();j++)
			{
				if(jq(a,i,j)<s)
				{
					ge++;
				}
			}
		}
		if(ge==k)
		{
			c=1;
			cout<<a<<endl;
			return ;
		}
		else if(ge>k)
		{
			continue;
		}
		else
		{
			qp.push("0"+a);
			qp.push("1"+a);
			qp.push(a+"0");
			qp.push(a+"1");
		}
	}
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>d>>t;
	while(t--)
	{
		c=0;
		cin>>n>>k;
		string s;
		cin>>s;
		if(s=="0")
		{
			cout<<"Impossible"<<endl;
			continue;
		}
		bfs(s);
		if(!c)
		{
			cout<<"Impossible"<<endl;
		}
	}
	return 0;
}
/*
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100
0 10
10 55
0000000000
*/

