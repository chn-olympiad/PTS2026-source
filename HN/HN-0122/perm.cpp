#include "perm.h"
using namespace std;
const int N=3e4+10;
int a[N],idx[N],vis[N];
vector<int> ans,b;
void init(int C,int T){
	return ;
}
vector<int> perm(int n){
	ans.clear(),b.clear();
	for(int i=0;i<=n;i++) vis[i]=0,idx[i]=a[i]=-1;
	if(n==1){
		ans.push_back(0);
		return ans;
	}
	int lst=1e6,k=0,l,r;
	for(int i=1;i<n;i++){
		k=query(i,n-1);
		if(k<lst) a[i-1]=k;
		lst=k;
		if(lst==0){
			l=r=i-1;
			break;
		}
	}
	if(lst!=0) l=r=n-1,a[n-1]=0;
	lst=1e6,k=0;
	for(int i=n-2;i>=l;i--){
		k=query(0,i);
		if(k<lst) a[i+1]=k;
		lst=k;
		if(lst==0) break;
	}
	for(int i=0;i<n;i++) if(a[i]>=0) vis[a[i]]=1,idx[a[i]]=i;
	for(int i=1;i<n;i++) if(vis[i]==1) b.push_back(i);
	int cnt=0;
	for(auto i:b){
		if(idx[i]<l){
			l--;
			while(idx[i]<l){
				if(a[l]==-1){
					while(vis[cnt]) cnt++;
					a[l]=cnt,vis[cnt]=1;
				}
				l--;
			}
		}
		else if(idx[i]>r){
			r++;
			while(idx[i]>r){
				if(a[r]==-1){
					while(vis[cnt]) cnt++;
					a[r]=cnt,vis[cnt]=1;
				}
				r++;
			}
		}
	}
	for(int i=0;i<n;i++) ans.push_back(a[i]);
	return ans;
}
/*
How can AC T2?
How can AC T3?
 
How can get just a bit points?
 
Maybe my T1's code is right and I will get 100 points.  
But is it enough? 
No!

What can I do?
I don't know.  
 
I always thick about the past.
The times of life stay in my head.
Who am I,I ask myself.

Oh,I'm just a Grade 9 student.

I don't need to get a very high grade,right?

So we will have a good luck.
 
-----
 
Why is there some jiaohu problem in the LianHeShengXuan2026?
Before today,I never did any JiaoHu problem. 
So what the maker of problem thick of?
 
If in the future there more and more JiaoHu problem in the world,I will be AFO.

And I am not the leader of the gengen team,and I am just a little character of the gengen team. 
 
The leader of the gengen team is NiuBiKeLaSi!
The leader of the gengen team is NiuBiKeLaSi!!
The leader of the gengen team is NiuBiKeLaSi!!!
 
I AK IOI!
*/
