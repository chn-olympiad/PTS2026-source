#include<iostream>
#define int long long
#define endl '\n'
using namespace std;
const int N=1e5+5;
int c,kkll,n,k,a[N],ge[N],gt[N];
pair<int,int> way[N]; 
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>kkll;
	while(kkll--){
		int f1=1;
		cin>>n>>k;
		for(int i=1;i<=n;i++){
			char c;
			cin>>c;
			a[i]=c-'0';
			if(a[i]==1) f1=0;
		}
		if(f1){
			if(n==1){
				cout<<"Impossible"<<endl;
				continue;
			} 
			for(int i=1;i<n;i++) ge[i]=ge[i-1]+i;
			for(int i=1;i<=2000;i++) gt[i]=1e18;
			for(int i=1;i<n;i++){
				for(int j=ge[i];j<=2000;j++){
					if(gt[j-ge[i]]+i+1<gt[j]){
						way[j].first=j-ge[i];
						way[j].second=i;
						gt[j]=gt[j-ge[i]]+i+1;
					}
				}
			}
			int minn=1e18,sum=ge[n-1]+n-1,cnt=0,op;
			int od=sum;
			while(sum<=k){
				if(gt[k-sum]+cnt<minn){
					minn=gt[k-sum]+cnt;
					op=cnt;
				}
				cnt++;
				sum+=n-1;
			}
			if(minn==1e18){
				cout<<"Impossible"<<endl;
				continue;
			}
			for(int i=1;i<=op+n;i++) cout<<0;
			int step=k-od-op*(n-1);
			while(step){
				cout<<1;
				for(int i=1;i<=way[step].second;i++) cout<<0;
				step=way[step].first;
			}
			cout<<endl;
			continue;
		}
		for(int len=1;len<=15;len++){
			int p=(1<<len)-1,op=0;
			for(int i=0;i<=p;i++){
				int f=0;
				for(int l=1;l<=len-n+1;l++){
					f=1;
					for(int r=l;r<=l+n-1;r++){
						if(((bool)(i&(1<<(len-r))))!=a[r-l+1]){
							f=0;
							break;
						}
					}
					if(f) break;
				}
				if(!f) continue;
				int sum=0;
				for(int l=1;l<=len;l++){
					for(int r=l;r<=min(len,l+n-1);r++){
						if(((bool)(i&(1<<(len-r))))<a[r-l+1]){
							sum+=len-r+1;
							break;
						}
						else if(((bool)(i&(1<<(len-r))))>a[r-l+1]){
							break;
						}
						else if(r!=l+n-1){
							sum++;
						}
					}
				}
				if(sum==k){
					for(int j=len-1;j>=0;j--){
						if(i&(1<<j)) cout<<1; 
						else cout<<0;
					}
					cout<<endl;
					op=1;
					break;
				}
			}
			if(op) break;
			if(len==15&&!op){
				cout<<"Impossible"<<endl;
			}
		}
	}
	return 0;
}
