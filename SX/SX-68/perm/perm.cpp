#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int c, int t){
	return ;
}
std::vector<int> perm(int n)
{
	vector<int> ans;
	int now=1;
	for(int i=0;i<n;i++)
	{
		if(query(i,i)) ans.push_back(0);
		else {ans.push_back(now);now++;}
	}
	return ans;
}