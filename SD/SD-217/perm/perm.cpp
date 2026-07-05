#include "perm.h"
#include <iostream>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <algorithm>
#include <vector>
#include <queue>
#include <map>
using namespace std;
int read(){
	int x=0,f=1;char ch = getchar();
	while(ch>'9'||ch<'0'){if(ch=='-')f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}
	return x*f;
}
const int N = 3e4+5;
int T,C;
int mx[105][105],p[105],cnt[105];
void init(int c,int t){
	C = c;T = t;
}
int d[N];
void calc(int n){
	for(int i=0;i<n;i++){
		int nw = 0;
		for(int j=0;j<n;j++){
			cnt[j] = 0;
		}
		for(int j=i;j<n;j++){
			cnt[p[j]]++;
			while(cnt[nw]){
				nw++;
			}
			mx[i][j] = nw;
		}
	}
//	cout<<"MX:"<<mx[0][n-1]<<"\n";
}
//int query(int l,int r){
//	return mx[l][r];
//
//	return read();
//}
bool chk(int n){
	for(int i=0;i<n;i++){
		int nw = 0;
		for(int j=0;j<n;j++){
			cnt[j] = 0;
		}
		for(int j=i;j<n;j++){
			cnt[p[j]]++;
			while(cnt[nw]){
				nw++;
			}
			if(nw!=mx[i][j]){
				return false;
			}
		}
	}
	return true;
}
bool vis1[N],vis2[N];
int pos[N];
vector<int>init1(int n){
	int nw = 1;
	vector<int>ans;
	for(int i=0;i<n;i++){
		vis1[i] = vis2[i] = 0;
	}
	pos[0] = 0;
	vis1[0] = vis2[0] = 1;
	for(int i=1;i<n;i++){
		int k = query(0,i);
		if(k!=nw){
			vis1[nw] = 1;vis2[i] = 1;
			pos[i] = nw;
			nw = k;
		}
	}
	nw = 0;
	for(int i=0;i<n;i++){
		if(vis2[i]){
			continue;
		}
		while(vis1[nw]){
			nw++;
		}
		pos[i] = nw;
		nw++;
	}
	for(int i=0;i<n;i++){
		ans.push_back(pos[i]);
	}
	return ans;
}
int vl[N];
int find(int n){//ÕÒÁã 
	int l=0,r=n-2,p=n-1;
	for(int i=0;i<n;i++){
		vl[i] = -1;
	}
	while(l<=r){
		int mid = (l+r)/2;
		vl[mid] = query(0,mid);
//		cout<<"MID:"<<mid<<" "<<vl[mid]<<"\n";
		if(vl[mid]>0){
			p = mid;
			r = mid-1;
		}else{
			l = mid+1;
		}
	}
	return p;
}
vector<int>init2(int n,int p){
	pos[p] = 0;
	int l=p,r=p;
	int nw = 1;
	while(nw!=vl[p]){
		l--;
		pos[l] = nw;
		nw++;
	}
	if(r!=n-1){
		r++;
		pos[r] = nw;
		nw++;
	}
	while(nw!=n-1){
		if(l!=0){
			if(query(l-1,r)!=nw){
				l--;
				pos[l] = nw;
				nw++;
			}else{
				r++;
				pos[r] = nw;
				nw++;
			}
		}else{
			r++;
			pos[r] = nw;
			nw++;
		}
	}
	if(l==1){
		pos[0] = n-1;
	}else{
		pos[n-1] = n-1;
	}
	vector<int>ans;
	for(int i=0;i<n;i++){
		ans.push_back(pos[i]);
	}
	return ans;
}
int sta[N],tp;
vector<int>init3(int n,int p){
	for(int i=0;i<n;i++){
		vis1[i] = vis2[i] = 0;
	}
	int nw = 1;
	pos[p] = 0;
	int l=p,r=p;tp = 0;
	vis1[0] = vis2[p] = 1;
//	cout<<"VL:"<<vl[p]<<" "<<nw<<" "<<p<<"\n";
	while(nw!=vl[p]){
		l--;
		int z = query(l,p);
		if(z!=nw){
			vis2[l] = 1;
			vis1[nw] = 1;
			pos[l] = nw;
			nw = z;
		}else{
			sta[++tp] = l;
		}
	}
//	cout<<"?????\n";
	if(r!=n-1){
		while(r!=n-1){
			r++;
			int z = query(l,r);
			if(z!=nw){
				vis2[r] = 1;
				vis1[nw] = 1;
				pos[r] = nw;
				nw = z;
				break;
			}else{
//				cout<<"R:"<<r<<"\n";
				sta[++tp] = r;
			}
		}
	}
//	cout<<"LR:"<<l<<" "<<r<<" "<<pos[29]<<"\n";
	while(l!=0&&r!=n-1){
		bool flg = 0;
		for(int p=1;l-p>=0&&r+p<=n-1;p++){
			int z = query(l-p,r+p);
//			cout<<"P:"<<p<<" "<<l-p<<" "<<r-p<<" "<<z<<" "<<nw<<"\n";
			if(z!=nw){
				int q = query(l-p,r);
				if(q!=nw){
					vis2[l-p] = 1;
					vis1[nw] = 1;
					pos[l-p] = nw;
					nw = q;
					for(int j=l-1;j>l-p;j--){
						sta[++tp] = j;
					}
					l = l-p;
					int R = r+p;
					while(nw!=z){
						r++;
						int zz = r==R?z:query(l,r);
						if(zz!=nw){
							vis2[r] = 1;
							vis1[nw] = 1;
							pos[r] = nw;
							nw = zz;
						}else{
							sta[++tp] = r;
						}
					}
//					while(r<R){
//						r++;
//						sta[++tp] = r;
//					}
				}else{
					q = query(l,r+p);
					vis2[r+p] = 1;
					vis1[nw] = 1;
					pos[r+p] = nw;
					nw = q;
					for(int j=r+1;j<r+p;j++){
						sta[++tp] = j;
					}
					r = r+p;
					int L = l-p;
					while(nw!=z){
						l--;
						int zz = l==L?z:query(l,r);
						if(zz!=nw){
							vis2[l] = 1;
							vis1[nw] = 1;
							pos[l] = nw;
							nw = zz;
						}else{
							sta[++tp] = l;
						}
					}
//					while(L<l){
//						l--;
//						sta[++tp] = l;
//					}
				}
//				cout<<"P:"<<p<<" "<<l<<" "<<r<<"\n";
				flg = 1;
				break;
			}
		}
		if(!flg){
			int q = min(l,n-1-r);
//			cout<<"LR:"<<l<<" "<<r<<" "<<l<<" "<<n-1-r<<"\n";		
			if(l<n-1-r){
				for(int i=r+1;i<=r+q;i++){
					sta[++tp] = i;
				}
				for(int p=q+1;r+p<=n-1;p++){
					int z = query(l,r+p);
//					cout<<"P:"<<p<<" "<<r+p<<"\n";
					if(z!=nw){
						vis2[r+p] = 1;
						vis1[nw] = 1;
						pos[r+p] = nw;
						nw = z;
						r = r+p;
						break;
					}else{
						sta[++tp] = r+p;
					}
				}
			}else{
				for(int i=l-1;i>=l-q;i--){
					sta[++tp] = i;
				}
				for(int p=q+1;l-p>=0;p++){
					int z = query(l-p,r);
					if(z!=nw){
						vis2[l-p] = 1;
						vis1[nw] = 1;
						pos[l-p] = nw;
						nw = z;
						l = l-p;
//						cout<<"P:"<<p<<"\n";
						break;
					}else{
						sta[++tp] = l-p;
					}
				}
			}
//			cout<<"ED:"<<l<<" "<<r<<"\n";
//			int L=l-p,R=r+p;
//			while(L<l){
//				l--;
//				sta[++tp] = l;
//				
//			}
//			while(r<R){
//				r++;
//				sta[++tp] = r;
//			}
		}
//		cout<<"LR:"<<l<<" "<<r<<"\n";
	}
//	while(1);
	if(!l&&r!=n-1){
//		cout<<"???:"<<l<<" "<<r<<"\n";
		while(r!=n-2){
			r++;
			int z = query(l,r);
			if(z!=nw){
				vis2[r] = 1;
				vis1[nw] = 1;
				pos[r] = nw;
				nw = z;
			}else{
				sta[++tp] = r;
			}
		}
		if(nw==n){
			sta[++tp] = n-1;
		}else{
			vis2[n-1] = 1;
			vis1[nw] = 1;
			pos[n-1] = nw;
		}
	}
	if(l&&r==n-1){
		while(l!=1){
			l--;
			int z = query(l,r);
			if(z!=nw){
				vis2[l] = 1;
				vis1[nw] = 1;
				pos[l] = nw;
				nw = z;
			}else{
				sta[++tp] = l;
			}
		}
//		cout<<"NW:"<<nw<<"\n";
		if(nw==n){
			sta[++tp] = 0;
		}else{
			vis2[0] = 1;
			vis1[nw] = 1;
			pos[0] = nw;
		}
	}
	nw = 0;
//	for(int i=0;i<n;i++){
//		cout<<"I:"<<i<<" "<<vis1[i]<<" "<<pos[i]<<"\n";
//	}
//	for(int i=1;i<=tp;i++){
//		cout<<"S:"<<i<<" "<<sta[i]<<"\n";
//	}
	for(int i=1;i<=tp;i++){
		while(vis1[nw]){
			nw++;
		}
		pos[sta[i]] = nw;
		nw++;
	}
//	cout<<"POS:"<<pos[29]<<" "<<"\n";
	vector<int>ans;
	for(int i=0;i<n;i++){
		ans.push_back(pos[i]);
	}
	return ans;
}
vector<int> perm(int n) {
	if(C>=1&&C<=3){
		for(int i=0;i<n;i++){
			for(int j=i;j<n;j++){
				mx[i][j] = query(i,j);
			}
		}
		for(int i=0;i<n;i++){
			p[i] = i;
		}
		do{
			if(chk(n)){
				vector<int>ans;
				for(int i=0;i<n;i++){
					ans.push_back(p[i]);
				}
				return ans;
			}
		}while(next_permutation(p,p+n));
		vector<int>ans;
		for(int i=0;i<n;i++){
			ans.push_back(i);
		}
		return ans;
	}
	if(C==9||C==10){
		return init1(n);
	}
	int p = find(n);
	if(C==11||C==12){
		return init2(n,p);
	}
	return init3(n,p);
}
//int main(){
////	freopen(".in","r",stdin);
////	freopen(".out","w",stdout);
//	int c,t;
//	c = read();t = read();
//	init(c,t);
//	while(t--){
//		int n = read();
//		for(int i=0;i<n;i++){
//			p[i] = read();
//		}
//		calc(n);
//		vector<int>ans = perm(n);
//		
//		for(int x:ans){
//			cout<<x<<" ";
//		}
//		cout<<"\n";
//	}
//	return 0;
//}
