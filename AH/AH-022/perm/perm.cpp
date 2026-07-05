#include<bits/stdc++.h>
#include "perm.h"

#define forr(i,a,b) for(int i=(a);i<=(b);i++)
#define roff(i,a,b) for(int i=(a);i>=(b);i--)
using namespace std;
int C,T;
void init(int c, int t) {
	C=c,T=t;
    return;
}
const int N=3e4+10;
int a[N],pd[N];
/*
int answer[N],cnt[N],ss,my[N];
int query(int l,int r){ss++;
	forr(i,l,r)cnt[answer[i]]++;
	int anss=0;
	forr(i,0,0x3f3f3f3f){
		if(!cnt[i]){
			anss=i;break;
		}
	}
	forr(i,l,r)cnt[answer[i]]=0;
	return anss;
}
int query2(int l,int r){
	forr(i,l,r)cnt[my[i]]++;
	int anss=0;
	forr(i,0,0x3f3f3f3f){
		if(!cnt[i]){
			anss=i;break;
		}
	}
	forr(i,l,r)cnt[my[i]]=0;
	return anss;
}*/

int ask(int l,int r){
	return query(l-1,r-1);
}
queue<int> q;
std::vector<int> perm(int n) {
	int l=1,r=n;
	if(C==9||C==10)l=1;
	else{
		while(l<r){
			int mid=(l+r)/2;
			if(ask(1,mid)==0)l=mid+1;
			else r=mid;
		}
	}
	forr(i,1,n)a[i]=-1;
	a[l]=0;pd[0]=1;
	int nl=l,nr=l;
	forr(i,1,n-1){
		if(pd[i])continue;
		int v=-1;
		if(!(nl==1||nr==n))v=ask(1,nr);
		if(nl==1||(v<=i&&v!=-1)){
			//ri
			while(nr<n){
				nr++;
				v=ask(nl,nr);
				if(v>i){
					break;
				}else{
					q.push(nr);
				}
			}
			a[nr]=i;
			pd[i]=1;
			int tmp=i+1;
			while(tmp<=v-1){
				int pos=q.front();
				q.pop();
				a[pos]=tmp;
				pd[tmp]=1;tmp++;
			}
		}else{
			//lf
			while(nl>1){
				nl--;
				v=ask(nl,nr);
				if(v>i)break;
				else{
					q.push(nl);
				}
			}
			a[nl]=i;
			pd[i]=1;
			int tmp=i+1;
			while(tmp<=v-1){
				int pos=q.front();
				q.pop();
				a[pos]=tmp;
				pd[tmp]=1;tmp++;
			}
		}
	}
	vector<int> aa;
	forr(i,1,n)aa.push_back(a[i]);
	forr(i,1,n)a[i]=pd[i]=0;
	return aa;
}/*
int x;
bool ck(){
	forr(i,0,x-1)
		forr(j,i,x-1){
			if(query(i,j)!=query2(i,j))return 0;
		}
	return 1;
}

int main(){
	ios::sync_with_stdio(0);
	freopen("perm.in","r",stdin);
	cin>>C>>T;
	while(T--){
		cin>>x;ss=0;
		forr(i,0,x-1)cin>>answer[i];
		vector<int> gg=perm(x);
		forr(i,0,x-1)my[i]=gg[i];
		cout<<ss<<endl;
		cout<<ck();
		cout<<endl;
	}
	return 0;
}
*/
