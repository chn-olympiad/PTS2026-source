#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=5e5+5;
int a[N],t[N];
//int tong[N];
int op[N];
//int query(int l,int r)
//{
//	memset(tong,0,sizeof(tong));
//	for(int i=l;i<=r;i++)tong[op[i]]++;
//	for(int i=0;i<=5e5;i++)if(tong[i]==0)return i;
//}
void init(int c, int t) {
//	op[6]=1;
//	op[5]=6;wozhenbuhuiyongzhewanyi
//	op[4]=2;zheyinggaishiyonglaiganshenmede
//	op[3]=2;
//	op[2]=0;
//	op[1]=1;
    return;
}//shenmewanyi
//yuanshirendefennu
vector<int> perm(int n) {
	freopen("perm.in","r",stdin);
	freopen("perm.out","w",stdout);
//	freopen("perm.in","r",stdin);
//	freopen("perm.out","w",stdout);emm,daodijiabujiafropen
	int cnt=0;
	for(int i=1;i<=n;i++)a[i]=30001;
    vector<int>ans;
    for(int i=1;i<=n;i++)if(query(i,i)==1)t[++cnt]=i,a[i]=0;
    if(cnt==0)
    {
    	for(int i=1;i<=n;i++)ans.push_back(1);
    	return ans;
	}
	//keyongerfenleisiyuxianduanshuyouhua
	int nw=1,lst=-1;
	for(int i=1;i<=n;i++)
	{
		if(nw>cnt)break;
		if(a[i]==0)
		{
			if(lst==2)a[i-1]=1;
			lst=-1;
			nw++;
			continue;
		}
		int x=query(i,t[nw]);
//		cout<<i<<" "<<t[nw]<<" "<<query(i,t[nw])<<'\n';
		if(lst==-1)
		{
			lst=x;
			continue;
		}
		if(lst!=x)
		{
			if(x==1)a[i-1]=1;
			else a[i-1]=lst-1;
		}
		lst=x;
	}//landeyouhuale
	nw=1,lst=-1;
	for(int i=t[nw]+1;i<=n;i++)
	{
		if(nw>cnt)break;
		if(a[i]==0)
		{
			lst=-1;
			continue;
		}
		int x=query(t[nw],i);
		if(x==2&&lst==-1)a[i]=1;
		if(lst==-1)
		{
			lst=x;
			continue;
		}
		if(lst!=x)a[i]=lst;
		lst=x;
	}//fanzhenghuiCE
    for(int i=1;i<=n;i++)ans.push_back(a[i]);
//	for(int i=0;i<n;i++)cout<<ans[i]<<" ";
    return ans;
}//**,jigeyuebuxueOI,zenmeshengxuanjinhuachengzheyangle,geituiyilaodengleyiyidianzhenhan,baolingle
//int main()
//{
//	init(0,1);
//	perm(6);
//}
