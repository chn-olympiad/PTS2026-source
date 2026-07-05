#include<bits/stdc++.h>
using namespace std;
#include "starmap.h"
//#include "grader.cpp"
void init(int c, int t) {
    return;
}
void inv(vector<int> v){
//	for(auto i:v)cout<<i<<' ';
//	cout<<endl;
	invert(v);
}
int e[505][505],sum[505],sumbian;
void fan(int x,int y){
	e[x][y]^=1,e[y][x]^=1;
	if(e[x][y]==1)sumbian++,sum[x]++,sum[y]++;
	else sumbian--,sum[x]--,sum[y]--;
}
void shan(int a1,int a2,vector<int> v){
	v.push_back(a1);
	inv(v);
	v.pop_back();
	v.push_back(a2);
	inv(v);
}
void ju(int a1,int a2,int a3,int a4,int k){
//	cout<<"JU"<<a1<<' '<<a2<<' '<<a3<<' '<<a4<<endl;
	if(k==3){
		vector<int> v1;
		v1.push_back(a2);
		v1.push_back(a4);
		v1.push_back(a1);
		inv(v1);
		v1.pop_back();
		v1.push_back(a3);
		inv(v1);
		return;
	}
	vector<int> v;
	k-=2;
	int tp=0;
	while(k){
		tp++;
		if(tp!=a1&&tp!=a2&&tp!=a3&&tp!=a4)v.push_back(tp),k--;
	}
	v.push_back(a3);
	shan(a1,a2,v);
	v.pop_back();
	v.push_back(a4);
	shan(a1,a2,v);
}
void sanjiao(int a1,int a2,int a3,int a4,int a5,int a6,int k){
	for(int i=1;i<=2;++i){
		if(a1>a2)swap(a1,a2);
		if(a2>a3)swap(a2,a3);
		if(a4>a5)swap(a4,a5);
		if(a5>a6)swap(a5,a6);
	}
//	cout<<"SANJIAO"<<a1<<' '<<a2<<' '<<a3<<' '<<a4<<' '<<a5<<' '<<a6<<endl;
	if(a1==a4){
		if(a2==a5){
//			//1;
			ju(a1,a3,a2,a6,k);
		}else if(a2==a6){
//			//2;
			ju(a1,a3,a2,a5,k);
		}else if(a3==a5){
//			//3;
			ju(a1,a2,a3,a6,k);
		}else if(a3==a6){
			//4;
			ju(a1,a2,a3,a5,k);
		}else{
			//5;
			ju(a1,a5,a3,a2,k);
			ju(a1,a3,a5,a6,k);
		}
	}else if(a1==a5){
		if(a2==a6){
			//6;
			ju(a1,a3,a2,a4,k);
		}else if(a3==a6){
			//7;
			ju(a1,a2,a3,a4,k);
		}else{
			//8;
			ju(a1,a4,a3,a2,k);
			ju(a1,a3,a4,a6,k);
		}
	}else if(a1==a6){
		//9;
		ju(a1,a4,a3,a2,k);
		ju(a1,a3,a4,a5,k);
	}else if(a2==a4){
		if(a3==a5){
			//10;
			ju(a2,a1,a3,a6,k);
		}else if(a3==a6){
			//11;
			ju(a2,a1,a3,a5,k);
		}else{
			//12;
			ju(a2,a5,a3,a1,k);
			ju(a2,a3,a5,a6,k);
		}
	}else if(a2==a5){
		if(a3==a6){
			//13;
			ju(a2,a1,a3,a4,k);
		}else{
			//14;
			ju(a2,a4,a3,a1,k);
			ju(a2,a3,a4,a6,k);
		}
	}else if(a2==a6){
		//15;
		ju(a2,a5,a3,a1,k);
		ju(a2,a3,a5,a4,k);
	}else if(a3==a4){
		//16;
		ju(a3,a5,a1,a2,k);
		ju(a3,a2,a5,a6,k);
	}else if(a5==a3){
		//17;
		ju(a3,a4,a1,a2,k);
		ju(a3,a2,a4,a6,k);
	}else if(a3==a6){
		//18;
		ju(a3,a5,a1,a2,k);
		ju(a3,a2,a5,a4,k);
	}else{
		//19;
		ju(a1,a2,a3,a5,k);
		ju(a1,a3,a5,a4,k);
		ju(a1,a4,a6,a5,k);
	}
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
	int cnt=0;
	memset(e,0,sizeof(e));
	memset(sum,0,sizeof(sum));
	sumbian=0;
	for(int i=1;i<=n;++i){
		for(int j=i+1;j<=n;++j)fan(i,j);
	}
	int ans=0;
	if(n%2==0)ans+=n;
    for(int i=0;i<u.size();++i){
    	fan(u[i],v[i]);
    	if(sum[u[i]]%2==0)ans--;
    	else ans++;
    	if(sum[v[i]]%2==0)ans--;
    	else ans++;
	}
	int res=0;
	vector<int> nd;
//	cout<<n<<' '<<m<<' '<<k<<' '<<p<<' '<<' '<<(k-3)%4<<endl;
	if(k%4==0){
		res=n*(n-1)/2-(n*(n-1)/2-m)%2;
	}else if(k%4==1){
		if(ans==0){
			if(m%2!=(n*(n-1)/2)%2)res=n*(n-1)/2-3;
			else res=n*(n-1)/2;
		}else{
			if(m%2!=(n*(n-1)/2-ans/2)%2)res=n*(n-1)/2-ans/2-1;
			else res=n*(n-1)/2-ans/2;
		}
	}else if(k%4==2){
		res=n*(n-1)/2;
	}else if(k%4==3){
		res=n*(n-1)/2-ans/2;
	}
	report(res);
	return;
	if(k==2){
		for(int i=1;i<=n;++i){
			for(int j=i+1;j<=n;++j){
				if(e[i][j]){
					vector<int> op;
					op.push_back(i);
					op.push_back(j);
					inv(op);
				}
			}
		}
		return;
	}
	res=(n*(n-1))/2-res;
//	cout<<"SUMBIAN="<<sumbian-res<<' '<<res<<endl;
	if(k%4==3||k%4==2){
		if(res%2!=sumbian%2){
			vector<int> vv;
			for(int i=1;i<=k;++i)vv.push_back(i);
			cnt++;
			inv(vv);
			for(int i=1;i<=k;++i){
				for(int j=i+1;j<=k;++j)fan(i,j);
			}
		}
	}
	//先随机一半 
	bool flagg=true;
	if(k%4==3||k%4==2)flagg=false;
	int cntflag=cnt;
//	cout<<"CNTFLAG="<<cntflag<<endl;
	mt19937 myrand(time(0));
	while(sumbian>n*(n-1)/4||(cntflag%2!=cnt%2&&(!flagg))){
		vector<int> vv;
		bool vis[505];
		memset(vis,0,sizeof(vis));
		int tp=k;
		while(tp){
			int nw=myrand()%n+1;
			if(!vis[nw]){
				vis[nw]=1;
				tp--;
				vv.push_back(nw);
			}
		}
		int summ=0;
		for(int i=0;i<k;++i){
			for(int j=i+1;j<k;++j)summ+=e[vv[i]][vv[j]];
		}
		if(summ>k*(k-1)/4){
			cnt++;
			if(cnt>p)return;
			inv(vv);
			for(int i=0;i<k;++i){
				for(int j=i+1;j<k;++j)fan(vv[i],vv[j]);
			}
		}
	}
//	cout<<"SUMBIAN="<<sumbian-res<<endl;
	//然后寻找长度大于3的链
	bool flag;
	for(int tim=1;tim<=5;++tim){
		for(int i=1;i<=n;++i){
			for(int j=1;j<=n;++j){
				if(sum[i]==0)break;
				if(!e[i][j]||sum[j]==1||i==j)continue;
				flag=true;
				for(int x=1;x<=n&&flag;++x){
					if(x==j||x==i||!e[j][x]||sum[x]==1)continue;
					for(int y=1;y<=n&&flag;++y){
						if(!e[x][y]||y==i||y==j||y==x)continue;
						cnt+=4;
						if(k==3)cnt-=2;
						flag=false;
	//					cout<<sumbian<<' '<<p-cnt<<' '<<e[i][j]<<' '<<e[j][x]<<' '<<e[x][y]<<' '<<e[y][i]<<endl;
						if(cnt>p)return;
						ju(i,j,x,y,k);
						fan(i,j);
						fan(j,x);
						fan(x,y);
						fan(y,i);
					}
				}
			}
		}
	}
//	cout<<sumbian-res<<' '<<p-cnt<<' '<<1.0*(p-cnt)/(sumbian-res)<<"OKOKOK\n";
//	for(int i=1;i<=n;++i){
//		for(int j=i+1;j<=n;++j){
//			cout<<e[i][j]<<' ';
//		}
//		cout<<endl;
//	}
	if(k%2==1){
		int ss[7],tp=0;
		memset(ss,0,sizeof(ss));
		while(sumbian>res){
			for(int i=1;i<=n;++i){
				for(int j=1;j<=n;++j){
					if(!e[i][j])continue;
					flag=true;
					for(int x=1;x<=n&&flag;++x){
						if(!e[j][x]||x==i)continue;
//						cout<<"NISANJIAO"<<i<<' '<<j<<' '<<x<<endl;
						if(tp==0){
							ss[1]=i,ss[2]=j,ss[3]=x;
						}else{
							ss[4]=i,ss[5]=j,ss[6]=x;
							cnt+=12;
							if(k==3)cnt-=6;
							if(cnt>p)return;
							sort(ss+1,ss+4);
							sort(ss+5,ss+7);
							sanjiao(ss[1],ss[2],ss[3],ss[4],ss[5],ss[6],k);
							tp=-1;
						}
						fan(i,j);
						fan(j,x);
						fan(x,i);
						tp++;
					}
				}
			}
		}
	}
}
