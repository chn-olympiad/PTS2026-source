#include<bits/stdc++.h>
#include "perm.h"
#define pii pair<int,int>
#define fi first
#define se second
#define mod 998244353
#define INF 1e18
using namespace std;

vector<int> ans;
int a[30005],in[30005];

int C;

void init(int c,int t){
	C=c;return;
}

void solve0(int n){
	for(int i=0;i<n;i++)a[i]=0,in[i]=0;
	int l=0,r=n-1,mid,pos;
	while(1){
		mid=(l+r)/2;
		int now=query(l,mid);
		if(now>0)r=mid;
		else l=mid+1;
		if(l==r){pos=l;break;}
	}
	a[pos]=0;int lst=query(0,pos);
	//cout<<lst<<"\n";
	in[0]=pos+1;
	for(int i=pos+1;i<n;i++){
		int now=query(0,i);
		if(now>lst){
			//cout<<lst<<" "<<i<<"\n";
			a[i]=lst,in[lst]=i+1,lst=now;
		}
	}
	lst=query(pos,n-1);
	for(int i=pos-1;i>=0;i--){
		int now=query(i,n-1);
		if(now>lst)a[i]=lst,in[lst]=i+1,lst=now;
	}
	//for(int i=0;i<n;i++)cout<<a[i]<<" ";cout<<"\n";
	for(int i=1,k=0;i<n;i++){
		if(in[i]&&in[i]-1>pos){
			for(int j=in[i]-2;j>pos&&!a[j];j--){
				while(in[k])k++; a[j]=k;k++;
			}
		}
		if(in[i]&&in[i]-1<pos){
			for(int j=in[i];j<pos&&!a[j];j++){
				while(in[k])k++; a[j]=k;k++;
			}
		}
	}
}

void solve1(int n){
	for(int i=0;i<n;i++)a[i]=0,in[i]=0;
	int lst=1;in[0]=1;
	for(int i=1;i<n;i++){
		int now=query(0,i);
		if(now>lst){
			a[i]=lst,in[lst]=i,lst=now;
		}
	}
	//for(int i=0;i<n;i++)cout<<a[i]<<" ";cout<<"\n";
	for(int i=1,k=0;i<n;i++){
		if(in[i]){
			//cout<<in[i]-1<<"\n";
			for(int j=in[i]-1;j>0&&!a[j];j--){
				while(in[k])k++; a[j]=k;k++;
			}
		}
	}
	//for(int i=0;i<n;i++)cout<<a[i]<<" ";cout<<"\n";
}
void solve2(int n){
	for(int i=0;i<n;i++)a[i]=0,in[i]=0;
	int l=0,r=n-1,mid,pos;
	while(1){
		mid=(l+r)/2;
		int now=query(l,mid);
		if(now>0)r=mid;
		else l=mid+1;
		if(l==r){pos=l;break;}
	}
	if(pos>=n/2){
		int lst=query(0,pos);
		for(int i=pos+1;i<n;i++){
			int now=query(0,i);
			if(now>lst){
				a[i]=lst,in[lst]=i,lst=now;
			}
		}
		for(int i=pos-1,k=1;i>=0;i--){
			while(in[k])k++; a[i]=k;k++;
		}
	}
	else{
		int lst=query(pos,n-1);
		for(int i=pos-1;i>=0;i--){
			int now=query(i,n-1);
			if(now>lst){
				a[i]=lst,in[lst]=i,lst=now;
			}
		}
		for(int i=pos+1,k=1;i<n;i++){
			while(in[k])k++; a[i]=k;k++;
		}
	}
	//for(int i=0;i<n;i++)cout<<a[i]<<" ";cout<<"\n";
}

vector<int> perm(int n){
	int c=C;
	if(c>=9&&c<=10)solve1(n);
	else if(c>=11&&c<=12)solve2(n);
	else solve0(n);
	ans.clear();
	for(int i=0;i<n;i++)ans.push_back(a[i]);//,cout<<a[i]<<" ";
	//cout<<"\n";
	return ans;
}

/*
如果新加入的这个元素在所有更小的元素形成的最短区间之间，那就无所谓顺序
否则就一定不能变顺序
我觉得在找0的时候，如果一侧没有，那么在接下来的时候应该把这一段也加上
这样应该能提供一些优势

算了，不想了，感觉拼上性质加暴力能拿不少分 
*/


