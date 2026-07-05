#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int cc; 
void init(int c,int t){
	cc=c;
	return;
}
const int N=3e4+5;
int a[N],anss[N],b[N];
int pre[N],suf[N];
vector<int>v;
void del(int x){
	pre[suf[x]]=pre[x];
	suf[pre[x]]=suf[x];
}
//int query(int l,int r){
//	
//	return 0;
//}
bool vis[N];
map<pair<int,int>,int>mp;
std::vector<int> perm(int n){
	mp.clear();
	memset(pre,0,sizeof(pre));
	memset(a,0,sizeof(a));
	memset(anss,-1,sizeof(anss));
	memset(suf,0,sizeof(suf));
	memset(vis,0,sizeof(vis));
	v.clear();
	for(int i=1;i<=n;i++){
		pre[i]=i-1;
		suf[i]=i+1;
	}
	int l=1,r=n,p;
	b[1]=a[n]=n;
	while(l<=r){
		int mid=l+r>>1;
		if(n!=mid)a[mid]=query(0,mid-1);
		vis[mid]=1;
		if(a[mid]){
			p=mid;
			r=mid-1;
		}
		else l=mid+1;
	}
	for(int i=2;i<=p;i++){
		b[i]=query(i-1,n-1);
	}
	for(int i=p;i<n;i++){
		if(!vis[i])a[i]=query(0,i-1);
	}
	anss[p]=0;
	int lp,rp;
	if(a[p]>1){
		int l=1,r=p-1,tot=0;
		while(l<=r){
			int mid=l+r>>1;
			if(b[mid]!=1){
				tot=mid;
				l=mid+1;
			}
			else r=mid-1;
		}
		anss[tot]=1;
		lp=tot,rp=p;
	}
	else {
		int l=p+1,r=n,tot=0;
		while(l<=r){
			int mid=l+r>>1;
			if(a[mid]!=1){
				tot=mid;
				r=mid-1;
			}
			else l=mid+1;
		}
		anss[tot]=1;
		lp=p,rp=tot;
	}
	del(lp);
	del(rp);
	int x=lp+1;
//	if(cc==9||cc==10)b[1]=n;
	for(int i=2;i<n;i++){
//		cout<<i<<" "<<lp<<" "<<rp<<"\n";
		if(a[rp]>i){
			if(b[lp]>i){
				anss[x]=i;
				del(x);
				x=suf[x];	
			}
			else {//在左边 
				int l=1,r=lp-1,tot=0;
				while(l<=r){
					int mid=l+r>>1;
					if(b[mid]>i){
						tot=mid;
						l=mid+1;
					}else r=mid-1;
				}
				anss[tot]=i;
				x=suf[tot];
				lp=tot;
				del(lp);
			}
		}
		else {
			int l=rp+1,r=n,tot=0;
			while(l<=r){
				int mid=l+r>>1;
				if(a[mid]>i){
					tot=mid;
					r=mid-1;
				}else l=mid+1;
			}
			anss[tot]=i;
//			x=pre[tot];
			rp=tot;
			del(rp);
		}
	}
	for(int i=1;i<=n;i++){
		v.push_back(anss[i]);
	}
	return v;
}
//int main(){
//	perm(6);
//}
/*
8:57 n+log(n)-1
感觉不太会用这个init
但是我不用c是不是也用不到init 
诶诶还比这个要小一些，但却是不是n次 
9:30不是绝望了，弄了10min没用明白他怎么用的，我用他给出的template_perm.cpp都无法得到输出，输入完exe直接关闭了/fad 
10:00草泥马的我终于会了，那个.exe也要他妈的拖到cmd里面 
成功浪费40min！！！！！ 
10:23 草泥马，假了 
现在只会nlog了 
爱爱，随机数据还挺优秀但是n-1 n-3 n-5..1 0 2 ...n 能给我卡到0.8nlogn
鱼鱼了 
11：11 差不多55 pts，先放了
哦不是出去上了个厕所，我是傻逼吧
这样是 2n 的 
ooo11：45通过 2n次做法。

但是我总是觉得这个题做过，是我的幻觉吗/yiw 

欸有我日怎么只有65pts 
哦哦好像不止 还有A一共70pts 
延时15min是啥阴
欸有卧槽感谢加时，现在是13:35，我写完了n+log(n) 
*/
