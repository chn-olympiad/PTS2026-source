#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
typedef long long ll;
int C;
void init(int c,int t){
	C=c;
}
int p[12][12],m,cnt[30010];
vector<int> v;
int mex(){
	for(int i=0;i<m;i++)if(!cnt[i])return i;
	return m;
}
bool check(){
//	for(int i:v){
//		cout<<i<<" ";
//	}
//	cout<<'\n';
	for(int l=0;l<m;l++){
		memset(cnt,0,sizeof(cnt));
		for(int r=l;r<m;r++){
			cnt[v[r]]=1;
//			for(int j:v2)cout<<j<<" ";
//			cout<<'\n';
//			cout<<l<<" "<<r<<" "<<mex(v2)<<" "<<p[l][r]<<'\n';
			if(mex()!=p[l][r])return 0;
		}
	}
	return 1;
}
int fl=0,vis[30010];
void dfs(int x){
	if(fl)return ;
	if(x>m){
		if(check())fl=1;
//		cout<<"\n\n";
		return ;
	}
	for(int i=0;i<m;i++){
		if(!vis[i]){
			vis[i]=1;
			v.push_back(i);
			dfs(x+1);
			if(fl)return ;
			v.pop_back();
			vis[i]=0;
		}
	}
} 
struct N{
	int vl,vr,l,r;
};
int pp[30010];
map<pair<int,int>,int> mp; 
std::vector<int> perm(int n){
	v.clear();
	if(C<=3&&n<=10){
		m=n;
		for(int l=0;l<n;l++){
			for(int r=l;r<n;r++){
				p[l][r]=query(l,r);
//				cout<<l<<" "<<r<<" "<<p[l][r]<<'\n';
			}
		}
		fl=0;
		dfs(1);
//		for(int i:v){
//			cout<<i<<" ";
//		}
//		cout<<'\n';
		return v;
	}
	else if(C>=9&&C<=10){
		m=n;
		for(int i=1;i<m;i++){
			pp[i]=query(0,i);
		}
		vector<N> vv;
		memset(vis,0,sizeof(vis));
		v.resize(m);
		for(int i=0;i<m;i++)v[i]=-1;
		v[0]=0;
		vis[0]=1;
		int now=1,pr=0;
		while(now<m){
			int l=pr+1,r=m-1;
			while(l<r){
				int mid=(l+r)>>1;
				if(pp[mid]>now)r=mid;
				else l=mid+1;
			}
			int mx=pp[r]-1;
			vv.push_back({now+1,mx,1,r-1});
			v[r]=now;vis[now]=1;
			pr=r;
			now=mx+1;
//			cout<<now<<'\n';
		}
		for(N i:vv){
//			cout<<i.l<<" "<<i.r<<" "<<i.vl<<" "<<i.vr<<'\n';
			for(int x=i.l,y=i.vl;x<=i.r&&y<=i.vr;x++,y++){
				while(v[x]!=-1)x++;
				v[x]=y;
				vis[y]=1;
			}
		}
		for(int i=0,j=0;i<v.size();i++){
			while(vis[j])j++;
			if(v[i]==-1){
				v[i]=j;
				vis[j]=1;
			}
		}
//		for(int i:v)cout<<i<<" ";
		return v;
	}
	else if(C>=11&&C<=12){
		mp.clear();
		m=n;
		int l=0,r=m-1;
		while(l<r){
			int mid=(l+r)>>1;
			if(query(0,mid))r=mid;
			else l=mid+1;
		}
		v.clear();
		v.resize(m);
		int p0=r;
		int pl=p0,pr=p0;
		v[p0]=0;
		int now=1;
		while(now<m){
			if(pl&&(mp.count({pl-1,pr})?mp[{pl-1,pr}]:(mp[{pl-1,pr}]=query(pl-1,pr)))>now){
				pl--;
				v[pl]=now;
				now++;
			}
			else{
				pr++;
				v[pr]=now;
				now++;
			}
		} 
		return v;
	}
	else if(C>=13&&C<=14){
		mp.clear();
		m=n;
		int now=0,l=0,r=m-1;
		v.resize(m);
		for(int i=0;i<m;i++){
			v[i]=-1;
		} 
//		cout<<6;
		memset(vis,0,sizeof(vis));
		while(l<r){
			int mid=(l+r)>>1;
			if(query(0,mid))r=mid;
			else l=mid+1;
		}
		int pl=l,pr=l;
		v[l]=now;
		vis[now]=1;
		now++;
		vector<N> vv;
		while(now<m){
			int la=0;
//			cout<<pl<<" "<<pr<<" "<<now<<'\n';
			if((mp.count({0,pr})?mp[{0,pr}]:mp[{0,pr}]=query(0,pr))>now){
				if((mp.count({pl-1,pr})?mp[{pl-1,pr}]:mp[{pl-1,pr}]=query(pl-1,pr))>now){
					l=r=pl-1;
					int mx=(mp.count({l,pr})?mp[{l,pr}]:mp[{l,pr}]=query(l,pr))-1;
					vv.push_back({now+1,mx,l+1,pr});
					v[l]=now;vis[now]=1;
					pl=l;
				}
				else{
	//				cout<<"Left:\n";
					l=0,r=pl-1;
						
					while(l<r){
						int mid=(l+r+1)>>1;
						if(mp.count({mid,pr}))la=mp[{mid,pr}];
						else la=mp[{mid,pr}]=query(mid,pr);
						if(la>now)l=mid;
						else r=mid-1;
	//					cout<<mid<<" "<<pr<<" "<<la<<'\n';
					}
					int mx=(mp.count({l,pr})?mp[{l,pr}]:mp[{l,pr}]=query(l,pr))-1;
					vv.push_back({now+1,mx,l+1,pr});
					v[l]=now;vis[now]=1;
					pl=l;
				}
			}
			else{
				if((mp.count({pl,pr+1})?mp[{pl,pr+1}]:mp[{pl,pr+1}]=query(pl,pr+1))>now){
					l=r=pr+1;
					int mx=(mp.count({pl,r})?mp[{pl,r}]:mp[{pl,r}]=query(pl,r))-1;
					vv.push_back({now+1,mx,pl,r-1});
					v[r]=now;
					vis[now]=1;
					pr=r;
//					cout<<now+1<<" "<<mx<<'\n';
				}
				else{
//				cout<<"Right:\n";
					l=pr+1,r=m-1;
					while(l<r){
						int mid=(l+r)>>1;
						if(mp.count({pl,mid}))la=mp[{pl,mid}];
						else la=mp[{pl,mid}]=query(pl,mid);
						if(la>now)r=mid;
						else l=mid+1;
	//					cout<<pl<<" "<<mid<<" "<<la<<'\n';
					}
					int mx=(mp.count({pl,r})?mp[{pl,r}]:mp[{pl,r}]=query(pl,r))-1;
					vv.push_back({now+1,mx,pl,r-1});
					v[r]=now;vis[now]=1;
					pr=r;
				}
			}
//			cout<<"\n\n";
//			cout<<l<<" "<<now<<" "<<v[l]<<'\n';
			now=(mp.count({pl,pr})?mp[{pl,pr}]:mp[{pl,pr}]=query(pl,pr));
//			cout<<now<<" ";
		}
		for(N i:vv){
//			cout<<i.l<<" "<<i.r<<" "<<i.vl<<" "<<i.vr<<'\n';
			for(int x=i.l,y=i.vl;x<=i.r&&y<=i.vr;x++,y++){
				while(v[x]!=-1)x++;
				v[x]=y;
				vis[y]=1;
			}
		}
		for(int i=0,j=0;i<v.size();i++){
			while(vis[j])j++;
			if(v[i]==-1){
				v[i]=j;
				vis[j]=1;
			}
		}
//		for(int i:v)cout<<i<<" ";
//		for(int i=0;i<n;i++){
//			memset(cnt,0,sizeof(cnt));
//			for(int j=i;j<n;j++){
//				cnt[v[j]]=1;
//				if(query(i,j)!=mex()){
//					cout<<i<<" "<<j<<" "<<query(i,j)<<" "<<mex()<<'\n';
//				}
//			}
//		}
//		cout<<8;
		return v;
	}
	else{
		mp.clear();
		m=n;
		int now=0,l=0,r=m-1;
		v.resize(m);
		for(int i=0;i<m;i++){
			v[i]=-1;
		} 
//		cout<<6;
		memset(vis,0,sizeof(vis));
		while(l<r){
			int mid=(l+r)>>1;
			if(query(0,mid))r=mid;
			else l=mid+1;
		}
		int pl=l,pr=l;
		v[l]=now;
		vis[now]=1;
		now++;
		vector<N> vv;
		int fl=0;
		while(now<m){
			if((mp.count({0,pr})?mp[{0,pr}]:mp[{0,pr}]=query(0,pr))>now){
//				cout<<"L\n";
				while((mp.count({pl,pr})?mp[{pl,pr}]:mp[{pl,pr}]=query(pl,pr))<=now)pl--;
				int mx=(mp.count({pl,pr})?mp[{pl,pr}]:mp[{pl,pr}]=query(pl,pr))-1;
				vv.push_back({now+1,mx,pl+1,pr});
				v[pl]=now;vis[now]=1;
				fl=0;
			}
			else{
//				cout<<"R\n";
				while((mp.count({pl,pr})?mp[{pl,pr}]:mp[{pl,pr}]=query(pl,pr))<=now)pr++;
				int mx=(mp.count({pl,pr})?mp[{pl,pr}]:mp[{pl,pr}]=query(pl,pr))-1;
				vv.push_back({now+1,mx,pl,pr-1});
				v[pr]=now;
				vis[now]=1;
				fl=1;
			}
////			cout<<"\n\n";
////			cout<<l<<" "<<now<<" "<<v[l]<<'\n';
			now=(mp.count({pl,pr})?mp[{pl,pr}]:mp[{pl,pr}]=query(pl,pr));
////			cout<<pl<<" "<<pr<<'\n';
////			cout<<now<<'\n';
////			cout<<now<<" ";
		}
		for(N i:vv){
//			cout<<i.l<<" "<<i.r<<" "<<i.vl<<" "<<i.vr<<'\n';
			for(int x=i.l,y=i.vl;x<=i.r&&y<=i.vr;x++,y++){
				while(v[x]!=-1)x++;
				v[x]=y;
				vis[y]=1;
			}
		}
		for(int i=0,j=0;i<v.size();i++){
			while(vis[j])j++;
			if(v[i]==-1){
				v[i]=j;
				vis[j]=1;
			}
		}
//		for(int i:v)cout<<i<<" ";
//		for(int i=0;i<n;i++){
//			memset(cnt,0,sizeof(cnt));
//			for(int j=i;j<n;j++){
//				cnt[v[j]]=1;
//				if(query(i,j)!=mex()){
//					cout<<i<<" "<<j<<" "<<query(i,j)<<" "<<mex()<<'\n';
//				}
//			}
//		}
//		cout<<8;
		return v;
	}
}
/*
0 1
10
0 9 8 7 6 5 4 3 2 1
*/
