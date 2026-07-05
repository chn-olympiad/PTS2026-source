#include<bits/stdc++.h>
using namespace std;
set<vector<int>>s[99];
const int N=255;
int vs[2][N][N];
int chk(vector<int>A)
{
	vector<int>B;
	int u=A[0],x=0,y=0;
	for(int i=0;i<A.size();i++)
		if(A[i]==u)
			++x;
		else
			break;
	for(int i=A.size()-1;~i;i--)
		if(A[i]==u)
			++y;
		else
			break;
	int s=(x+2*y)%3;
	if(!s)
		return 0;
	if(s==1)
		B.push_back(A[0]);
	for(int i:A)
		if(i!=A[0])
			B.push_back(i);
	if(s==2)
		B.push_back(A[0]);
	int p=1,q=1;
	for(int i=0,j=0,fl=1;i<B.size();i=j)
	{
		while(j<B.size()&&B[i]==B[j])
			++j;
		if(!B[i])
			fl=2;
		if((j-i)%3!=fl)
			p=0;
	}
	for(int i=0,j=0,fl=2;i<B.size();i=j)
	{
		while(j<B.size()&&B[i]==B[j])
			++j;
		if(!B[i])
			fl=1;
		if((j-i)%3!=fl)
			q=0;
	}
	return p|q;
}
int main()
{
	int m=5;
	vector<int>A;
	for(int i=0;i<m;i++)
		A.push_back(i);
	s[0].insert(A);
	vs[0][1][0]=vs[1][0][1]=1;
	for(int j=0;j<10;j++)
	{
		for(auto k:s[j])
		{
			vector<int>B,C={k.back(),k.back()};
			for(int i=0;i+1<k.size();i++)
				C.push_back(k[i]);
			for(int i=1;i<k.size();i++)
				B.push_back(k[i]);
			B.push_back(k[0]);
			B.push_back(k[0]);
			s[j+1].insert(B);
			s[j+1].insert(C);
			if(k[0]!=k.back())
			{
				for(int i:k)
					printf("%d ",i);
				puts("");
			}
		}
		printf("%d\n",s[j].size());
		puts("");
	}
}
