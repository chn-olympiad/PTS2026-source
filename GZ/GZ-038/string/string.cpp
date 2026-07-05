//GZ-038 张景奕 北京师范大学贵阳附属中学 
#include <bits/stdc++.h>

using namespace std;
const int N=206;
int c,T,n,k;
bitset <N> b,w;
int kth[60];
int get(int n,int m,bool out=0) {
	int cnt=0;
	for(int i=59;m&&i;i--) {
		if(m>=(i<n?kth[i]:(n-1)*i-kth[n-2]) ) {
			if(out) {
				cout<<'1';
				for(int j=1;j<=i;j++) cout<<'0'; 
			}
			cnt+=i+1;
			m-=(i<n?kth[i]:(n-1)*i-kth[n-2]);
		}
	}
	if(m) {
		if(out) cout<<"10";
		cnt+=2;
	}
	return cnt;
}

bool dfs(vector <int> a,int rr) {
	if(a.empty()) {
		int cnt=0;
		for(int l=0;l<rr;l++) {
			for(int r=l;r<rr;r++) {
				int i=l,j=0;
				for(;i<=r&&j<n;i++,j++) {
					if(w[i]==1&&b[j]==0) {
						break;
					}
					if(w[i]==0&&b[j]==1) {
						cnt++;
						break;
					}
				}
				if(i>r&&j<n) {
					cnt++;
				}
				if(cnt>k) return 0;
			}
		}
		
//		if(T<=1){
//		cerr<<cnt<<'\t'; for(int i=0;i<rr;i++) {
//			if(w[i]) cerr<<'1';
//			else cerr<<'0';
//		}cerr<<"\t\t";for(int i=0;i<n;i++) {
//			if(b[i]) cerr<<'1';
//			else cerr<<'0';
//		}cerr<<endl;}
		
		if(cnt==k) {
			for(int i=0;i<rr;i++) {
				if(w[i]) cout<<'1';
				else cout<<'0';
			}
			cout<<'\n';
			return 1;
		}
		return 0;
	}
	int p=a[a.size()-1];
	a.pop_back();
	if(dfs(a,rr)) return 1;
	w[p]=1;
	if(dfs(a,rr)) return 1;
	w[p]=0;
	return 0;
}

int main() {
	kth[1]=1;
	for(int i=2;i<60;i++) {
		kth[i]=kth[i-1]+i;
	}
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>c>>T;
	if(c>=4&&c<=6) {
		while(T--) {
			cin>>n>>k;
			cin>>b;
			if(n*(n-1)-kth[n-2]>k) {
				cout<<"Impossible\n";
				continue;
			}
			int add=(n-2)*(n-1)/2;
			int o=(k+add)/(n-1);
			int mor(k-(o*(n-1)-add));
			int mini=o+get(n,mor),ans=o,getk=mor;
			int lastres=1e9;
			for(int i=o-1;i>n;i--) {
				mor+=n-1;
				int res=i+get(n,mor);
				if(res>lastres) break;
				if(res<mini) mini=res,ans=i,getk=mor;
			}
			for(int i=1;i<=ans;i++) cout<<'0';
			get(n,getk,true);
			cout<<'\n';
			continue;
		}
	} else {
		while(T--) {
			cin>>n>>k;
			cin>>b;
			for(int i=0,j=n-1;i<j;i++,j--)
				if(b[i]!=b[j])
					b[i]=!b[i],b[j]=!b[j];
			
			int i=n;
			for(;i<=15;i++) {
				for(int j=0;j<=i-n;j++) {
					w={};
					for(int k=j,t=0;t<n;k++,t++) w[k]=b[t];
					vector <int> v;
					for(int k=0;k<j;k++) v.push_back(k);
					for(int k=j+n;k<i;k++) v.push_back(k);
					if(dfs(v,i)) {
						i=99;
						break;
					}
				}
			}
			if(i==16) {
				cout<<"Impossible\n";
			}
		}
	}
	return 0;
}
