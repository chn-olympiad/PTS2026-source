#include"starmap.h"
#include<bits/stdc++.h>
using namespace std;
void init(int id,int T){}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v)
{
	bitset<100> b[100];
	for(int i=0; i<m; i++)b[u[i]].set(v[i]);
	
}
