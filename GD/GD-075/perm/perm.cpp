#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=3e4+5;
int k,l,r,p,now,lst,lenb,lenc,tot,a[N],b[N],c[N],d[N],ans[N],wh[N];
bool vis[N];
vector<int> res;
void init(int c, int t){
	return;
}
vector<int> perm(int n){
	a[n-1]=a[0]=n;
	k=0;
	for(int i=0;i<n;i++) ans[i]=-1;
	for(int i=n-2;i>=0;i--){
		a[i]=query(0,i);
		if(a[i]==0){
			k=i+1;
			break;
		}
	}
	lenb=lenc=0;
	ans[k]=0;
	for(int i=k;i+1<n;i++) if(a[i]!=a[i+1]) ans[i+1]=a[i],b[++lenb]=i+1;
	for(int i=1;i<=k;i++) a[i]=query(i,n-1);
	for(int i=k;i>=1;i--) if(a[i]!=a[i-1]) ans[i-1]=a[i],c[++lenc]=i-1;
	int i=1,j=1,id=1;
	l=r=k;
	tot=0;
	while(i<=lenb||j<=lenc){
		if(i<=lenb&&(j>lenc||ans[b[i]]<ans[c[j]])){
			for(int w=r+1;w<b[i];w++) d[++tot]=w;
			r=b[i++];
		}
		else{
			for(int w=l-1;w>c[j];w--) d[++tot]=w;
			l=c[j++];
		}
	}
	i=j=id=1;
	l=r=k;
	lst=0;
	while(i<=lenb||j<=lenc){
		if(i<=lenb&&(j>lenc||ans[b[i]]<ans[c[j]])){
			for(int w=1;w<=ans[b[i]]-lst-1;w++) ans[d[id++]]=lst+w;
			lst=ans[b[i++]];
		}
		else{
			for(int w=1;w<=ans[c[j]]-lst-1;w++) ans[d[id++]]=lst+w;
			lst=ans[c[j++]];
		}
	}
	for(int i=0;i<n;i++) vis[i]=0;
	for(int i=0;i<n;i++) if(ans[i]!=-1) vis[ans[i]]=1;
	for(int i=0,j=0;i<n;i++){
		if(ans[i]!=-1) continue;
		while(vis[j]) j++;
		ans[i]=j++;
	}
	res.clear();
	for(int i=0;i<n;i++) res.push_back(ans[i]);
	return res;
}
