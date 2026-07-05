#include<bits/stdc++.h>
using namespace std;
struct sol1{
	int n,k,a[20],b[20];
	void mian(){
		cin>>n>>k;
		int ok=0;
		for(int i=1;i<=n;i++){
			a[i]=getchar();
			while(!('0'<=a[i]&&a[i]<='1')) a[i]=getchar();
			a[i]-='0';
//			cerr<<a[i]<<" ";
		}
//		cerr<<"\n";
		for(int len=1;len<=15;len++){
			if(ok) break;
			for(int l=0;l<(1<<len);l++){
				for(int i=1;i<=len;i++){
					if((l>>(i-1))&1) b[i]=1;
					else b[i]=0;
				}
				int f1=0;
				for(int i=0;i<=len-n;i++){
					int f2=1;
					for(int j=1;j<=n;j++){
						if(a[j]==b[i+j]);
						else{
							f2=0;
							break;
						}
					}
					if(f2){
						f1=1;
						break;
					}
				}
				if(!f1) continue;
				int res=0,sm=0;
				for(int i=1;i<=len;i++){
					sm=0;
					for(int j=i;j<=len;j++){
						if(sm==0){
							if(j-i+1>n) break;
							if(b[j]<a[j-i+1]) sm=1;
							else if(b[j]>a[j-i+1]) break;
						}
//						if(b[1]==0&&b[2]==1&&b[3]==0&&b[4]==1&&len==4) cerr<<i<<" "<<j<<" "<<sm<<"\n";
						if((sm==0&&j-i+1<n)||sm==1) res++;
					}
				}
//				if(b[1]==0&&b[2]==0&&b[3]==0&&b[4]==1&&b[5]==1&&b[6]==1&&b[7]==1&&len==7) cerr<<res<<"\n";
				if(res==k){
					for(int j=1;j<=len;j++){
						cout<<b[j];
					}
					cout<<"\n";
					ok=1;
					break;
				}
			}
		}
		if(!ok){
			cout<<"Impossible\n";
		}
	}
};
struct sol2{
	int n,k;
	int val[2010],cost[2010],f[2010];
	pair<int,int> r[2010];
	string S;
	void mian(){
		cin>>n>>k>>S;
		n--;
		for(int i=1;i<=k;i++){
			cost[i]=i+1;
			if(i<=n){
				val[i]=i*(i+1)/2;
			}
			else{
				val[i]=(2*i-n+1)*n/2;
			}
//			cerr<<i<<" "<<cost[i]<<" "<<val[i]<<"\n";
		}
		memset(f,0x3f,sizeof(f));
		f[0]=0;
		for(int i=1;i<=k;i++){
			for(int j=0;j<=k;j++){
				if(j+val[i]>k) break;
				if(f[j+val[i]]>f[j]+cost[i]){
					f[j+val[i]]=f[j]+cost[i];
					r[j+val[i]]={j,i};
				}
			}
		}
		int ans=1e9,pos=0,tk=0;
		for(int i=n+1;i<=k;i++){
			int w=k-val[i];
			if(w<0) break;
			int res=cost[i]+f[w];
			if(res<1e8&&res<ans){
				ans=res;
				pos=w;
				tk=i;
			}
		}
		for(int i=1;i<=tk;i++){
			cout<<"0";
		}
		if(ans<1e8){
			while(pos){
				auto [to,len]=r[pos];
				pos=to;
				cout<<"1";
				for(int i=1;i<=len;i++){
					cout<<"0";
				}	
			}
			cout<<"\n";
		}
		else{
			cout<<"Impossible\n";
		}
	}
};
struct sol3{
	int n,k;
	string S;
	void mian(){
		cin>>n>>k;
		cin>>S;
		if(k<n*(n+1)/2-1){
			cout<<"Impossible\n";
			return;
		}
		int ok=0;
		for(int tp=n;tp<=10000;tp++){
			int res=tp*(tp+1)/2-1;
			if(res>k) continue;
			int l=0,r=0,len=tp;
			while(res<k){
				l++;
				len++;
				res+=len;
			}
			while(res>k&&l>0){
				l--;
				r++;
				res--;
			}
			if(res==k){
				for(int i=1;i<=l;i++){
					cout<<"0";
				}
				for(int i=1;i<=tp;i++){
					cout<<"1";
				}
				for(int i=1;i<=r;i++){
					cout<<"0";
				}
				cout<<"\n";
				ok=1;
				break;
			}
		}
		if(!ok){
			cout<<"Impossible\n";	
		}
	}
};
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int cs,ct;
	cin>>cs>>ct;
	while(ct--){
		if(0<=cs&&cs<=3){
			sol1 t{};
			t.mian();
		}
		else if(4<=cs&&cs<=6){
			sol2 t{};
			t.mian();
		}
		else if(7<=cs&&cs<=9){
			sol3 t{};
			t.mian();
		}
		else{
			cout<<"Impossible\n";
		}
	}
}
