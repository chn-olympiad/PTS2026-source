#include "perm.h"
#include <bits/stdc++.h>
//靠怎么加freopen？？？？？ 
//萌新第一次打交互提还来两个
//咋测阳历啊
 
std::vector<bool>bj(3005);
std::vector<int>ans(30015);
void init(int c, int t) {
	return ;
} 
std::vector<int> perm(int n){
	for(int i=0;i<n;i++)
	{
		bj[i]=ans[i]=0;
	}
	ans[n-1]=query(0,n-2);
	ans[0]=query(1,n-1);
	bj[ans[0]]=1;
	bj[ans[n-1]]=1;
	int id0=-1,id1=-1;
	if(ans[0]==0)id0=0;
	if(ans[n-1]==0)id0=n-1;
	if(!id0)
	{
		for(int i=1;i<n-1;i++)
		{
			int k=query(0,i);
			if(k!=0)
			{
				id0=k;
				ans[k]=0;
				bj[0]=1;
				break;	
			}
		}
	}
	int cnt=1,idl=id0-1,idr=id0+1;
	int ql=query(idl,id0);
	int qr=query(id0,idr);
	while(true)
	{ 
		bool flag=0;
		if(ql==cnt)
		{
			ans[ql]=cnt;bj[cnt]=1;cnt++; 
			idl--;ql=query(idl,idr);
			flag=1;
		}
		if(qr==cnt)
		{
			ans[qr]=cnt;bj[cnt]=1;cnt++;
			idr++;qr=query(idl,idr);
			flag=1;
		}
		if(flag==0)break;
	}
	int id=0;
	for(int i=1;i<n-1;i++)
	{
		if(!ans[i])
		{
			while(true)
			{
				if(!bj[id])
				{
					break;
				}
				id++;
			}
			ans[i]=id;
		}
	}
    return ans;
}
