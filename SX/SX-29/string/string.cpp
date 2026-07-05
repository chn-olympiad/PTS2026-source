//string
#include<bits/stdc++.h>
using namespace std;
long long c,T,n,k,yu,ws,yi = INT_MAX,er = INT_MAX,zheng,you;
long long a[55] = {0,1,3,6,10,15,21,28,36,45,55,66,78,91,105,120,136,153,171,190,210,231,253,276,300,325,351,378,406,435,465,496,528,561,595,630,666,703,741,780,820,861,903,946,990,1035,1081,1128,1176,1225,1275};
string s;
bool r(long long top,long long ws){
	long long summ = 0;
	summ = top*ws;
	summ -= a[ws-1];
	if(summ == k){
		zheng = 1;
		return true;
	}else{
		long long cha = k-summ;
		for(int i = 1;i<=n;i++){
			for(int j = 1;j<=n;j++){
				if(j>=cha) break;
				if(a[i]+a[j] == cha){
					if(i+j<yi+er){
						yi = i;
						er = j;
					}
					you = 1;
					return true;
				}
			}
			if(i>=cha) break;
		}
		return false;
	}
}
void chu(long long yi,long long er,long long top){
	for(int i = 1;i<=top;i++) cout<<0;
	if(yi != 0){
		cout<<1;
		for(int i = 1;i<=yi;i++) cout<<0;
	}
	if(er != 0){
		cout<<1;
		for(int i = 1;i<=er;i++) cout<<0;
	}
    cout<<"\n";
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>T;
	while(T--){
		cin>>n>>k;
		cin>>s;
		if(a[n]>k){
			cout<<"Impossible"<<"\n";
		}else if(a[n] == k){
			for(int i = 1;i<=n;i++){
				cout<<0;
			}
			cout<<"\n";
		}else{
			long long ws = n-1;
			long long top = 0;
			if(n%2 == 0){
				top = (k/ws)+(n/2)-1;
			}else{
				top = (k/ws)+(n/2);
			}
			if(r(top,ws)){
				if(zheng == 1){
					chu(0,0,top);
				}else{
					chu(yi,er,top);
				}
			}else{
				while(!you){
					top = top-1;
					if(r(top,ws)){
						if(zheng == 1){
							chu(0,0,top);
						}else{
							chu(yi,er,top);
						}
					}
					if(top<n){
						cout<<"Impossible"<<"\n";
					}
				}
			}
		}
	}

	return 0;
}