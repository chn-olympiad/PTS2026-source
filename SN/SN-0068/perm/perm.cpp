#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int a[30001],cc,tt;
deque<int>psempty;
void init(int c,int t){
	cc=c,tt=t;
	srand(time(0));
}
vector<int>perm(int n){
	psempty.clear();
	int posl=0,posr=n-1;//确定0 
	if(cc==9||cc==10)
		posr=0;
	while(posr>posl){
		int mid=(posl+posr)>>1,tool=query(posl,mid);
		if(tool>0)
			posr=mid;
		else
			posl=mid+1;
	}
	a[posl]=0;
	int curl=posl,curr=posl,pre=1,mem=0;
	bool t=0,sth=0;
	for(int i=1;i<n;i++){
		if(pre>i){//当前区间内已经有这个数了 
			a[psempty.front()]=i;
			psempty.pop_front();
			continue;
		}
		if(posl==0||posr==n-1)
			t=(posr==n-1);
		else if(mem>i)//上一次这么选了，而且仍然管用 
			t=(sth);
		else if(mem==i)//上一次这么选了，而且只管用了一次  
			t=(!sth);
		else{
			sth=rand()%2;
			if(sth)
				mem=query(0,posr),t=(mem>i);
			else
				mem=query(posl,n-1),t=(mem<=i);
		}
		if(t){//右边已经填满，或左边有东西 
			for(int j=posl-1;j>=0;j--){
				int tool=query(j,posr);
				if(tool>i){//就是这里 
					a[j]=i;
					posl=j;
					pre=tool;//记录一下 
					break;
				}
				else
					psempty.push_front(j);//空位 
			}
		}
		else{
			for(int j=posr+1;j<n;j++){
				int tool=query(posl,j);
				if(tool>i){
					a[j]=i;
					posr=j;
					pre=tool;
					break;
				}
				else
					psempty.push_back(j);
			}
		}
	}
	vector<int>ans;
	for(int j=0;j<n;j++)
		ans.push_back(a[j]);
	return ans;
}
