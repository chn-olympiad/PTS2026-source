/*
∑¿Œ±±Í ∂£∫JZOI:zhw ^_^
*/
#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=3e4+10;
void init(int c, int t) {
    return;
}
vector<int> vc;
bool f[N];
std::vector<int> perm(int n) {
	vc.clear();
	memset(f,0,sizeof(f));
	int i=0;
	for(i=0;i<n-1;i++)
	{
		int x=query(i+1,n-1);
		/*cout<<i+1<<" "<<n-1<<"\n";
		cin>>x;*/
		if(!vc.empty()&&x==vc.back())
		{
			break;
		}
		vc.push_back(x);
		f[x]=1;
	}
	for(int i=0;i<n;i++) 
	{
		if(!f[i]) vc.push_back(i);
	}
    return vc;
} 
/*int main()
{
	perm(6);
	for(int i:vc) cout<<i<<" ";
	return 0;
}*/
