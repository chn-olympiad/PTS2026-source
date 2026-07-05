#include<bits/stdc++.h>
#include "perm.h"
#define ll long long
#define ull unsigned long long
using namespace std;
//fact:在两端和0之间却比自己那侧端点值还要大的数是无法确定的 
int mode=0;
void init(int c,int t){
//	cout<<c<<endl;
	if(1<=c&&c<=3) mode=1;//small
	else if(4<=c&&c<=8) mode=2;//n=100
	else if(9<=c&&c<=10) mode=3;//A
	else if (11<=c&&c<=12) mode=4;//B
	else if(13<=c&&c<=14) mode=5;//C
	else mode=6;//big
//	cout<<mode<<"\n\n";
}
int a[102][102];
int q[30005];
bool b[30005];
//short mp[30001][30001];
void pt(){
	for(int i=0;i<10;i++){
		for(int j=0;j<10;j++){
			cout<<a[i][j]<<' ';;
		}
		cout<<endl;
	}

	for(int i=0;i<10;i++){
		cout<<q[i]<<' ';
	}
	cout<<endl;
}
int N;
void workL(int n,vector<int> &v){
	q[0]=1;
	v[0]=0;
//		v[n-1]=query(0,n-2);
	b[0]=b[v[n-1]]=1;
//		printf("b[%d]=%d\n",v[n-1],b[v[n-1]]);
	for(int i=n-2;i>=0;i--){
		if(i>0) q[i]=query(0,i);//a[0][i]==min[i+1,n-1];
		if(i>=n-2) continue;
		if(q[i]<q[i+1]) v[i+1]=q[i],b[q[i]]=1;
		
	}
	
	for(int i=1,j=0;i<n;i++){
		while(b[j]){
//				printf("b[%d]=1,j++\n",j);
			b[j]=0,j++;
		} 
		if(v[i]==0) {
//				printf("v[%d]:%d->%d\n",i,v[i],j);
			v[i]=j,b[j]=1;
			
		}
	}
	for(int i=0;i<=n;i++) b[i]=0;
	return;
}
void workR(int n,vector<int> &v){
	q[n-1]=1;
	v[n-1]=0;
//		v[n-1]=query(0,n-2);
	b[0]=b[v[n-1]]=1;
//		printf("b[%d]=%d\n",v[n-1],b[v[n-1]]);
	for(int i=1;i<=n-1;i++){
		if(i<n-1) q[i]=query(i,n-1);//
		if(i<=1) continue;
		if(q[i]<q[i-1]) v[i-1]=q[i],b[q[i]]=1;
		
	}
//	for(auto i:v) cout<<i<<' ';
//	cout<<endl;
	for(int i=1,j=0;i<n-1;i++){
		while(b[j]){
//				printf("b[%d]=1,j++\n",j);
			b[j]=0,j++;
		} 
		if(v[i]==0) {
//				printf("v[%d]:%d->%d\n",i,v[i],j);
			v[i]=j,b[j]=1;
			
		}
	}
	
	for(int i=0;i<=n;i++) b[i]=0;
	return;
}
std::vector<int> perm(int n){
	N=n;
	vector<int> v;
	v.resize(n);
	if(mode==1||mode==2||mode==5||mode==6){//small data:query times = n2, n=10
		//1. find 0 and get the two sides
		memset(a,-1,sizeof a);
		int flag=0;
		v[0]=query(1,n-1);
		v[n-1]=query(0,n-2);
		b[v[0]]=b[0]=b[v[n-1]]=1;
		if(v[0]==0) flag=0;
		else if(v[n-1]==0) flag=n-1;
		else {
			int L=1,R=n-2;
			while(L<=R){
				int mid=(L+R)>>1;
//				printf("%d %d %d\n",L,R,mid);
				if(query(L,mid)==0) {//0 isn't in [L,mid]
					L=mid+1;
				}else{
					R=mid-1;
				}
			}
			flag=L;
//			cout<<flag<<endl;
		}//O(logn) find 0
		if(flag==0){
			workL(n,v);
		}
		else if(flag==n-1){
			workR(n,v);
		}
		else{
//			int t=0;
			for(int i=0;i<=flag;i++){//O(n2/4)
				for(int j=n-1;j>=flag;j--){
					a[i][j]=query(i,j);
					if(i>1&&a[i-1][j]>a[i][j]){
						v[i-1]=a[i][j];
						b[v[i-1]]=1;
					}
//					cout<<"test"<<++t<<endl;;
/*
1
20
10
3 1 2 0 4 5 6 7 8 9
*/
//					cout<<i<<' '<<j<<' '<<a[i][j]<<' '<<a[i][j+1]<<endl;
					if(j<n-2&&a[i][j]<a[i][j+1]){
//						cout<<j<<endl;
						v[j+1]=a[i][j];
						b[v[j+1]]=1;
					}
				}
			}
//			for(auto i:v) cout<<i<<' ';
//			cout<<endl;
			for(int i=1,j=1;i<n-1;i++){
				while(b[j]) {
					b[j]=0,j++;
				}
				if(i!=flag&&v[i]==0){
					v[i]=j,j++;
				}
			}
			
//			for(int i=1;i<=flag;i++){
//				for(int j=flag;j<n-1;j++){
//					if()
//					
//				}
//			}
//			int L=1,R=n-2;
//			while(L>0&&L<flag&&R>flag&&R<n-1){
//				int mid1=(L+flag)>>1,mid2=(flag+R)>>1;
//				
//			}
//			for(auto i:v) cout<<i<<' ';
//			cout<<endl;
			for(int i=0;i<n;i++) b[i]=0;
		}
		
	}
	else if(mode==3){//test 9~10->A:p0==0 O(n)
		v[0]=0;
//		v[n-1]=query(0,n-2);
		b[0]=b[v[n-1]]=1;
//		printf("b[%d]=%d\n",v[n-1],b[v[n-1]]);
		for(int i=n-1;i>=0;i--){
			q[i]=query(0,i);//a[0][i]==min[i+1,n-1];
			if(i==n-1) continue;
			if(q[i]<q[i+1]) v[i+1]=q[i],b[q[i]]=1;
			
		}
		
		for(int i=1,j=0;i<n;i++){
			while(b[j]){
//				printf("b[%d]=1,j++\n",j);
				b[j]=0,j++;
			} 
			if(v[i]==0) {
//				printf("v[%d]:%d->%d\n",i,v[i],j);
				v[i]=j,b[j]=1;
				
			}
		}//checked.10 pts get
//		for(auto i:v){
//			cout<<i<<' ';
//		}
//		cout<<endl;
		for(int i=0;i<=n;i++) b[i]=0;
		return v; 
	}
	else if(mode==4){//test 11~12->B:↓0 ↑  O(n+logn)
		int flag=0;
		v[0]=query(1,n-1);
		v[n-1]=query(0,n-2);
//		for(int i=0;i<n;i++) if(query(i,i)!=0) {
//			flag=i;break;//find k=0
//		}//O(n)

		int L=1,R=n-2;
		
		if(v[0]==0) flag=0;
		else if(v[n-1]==0) flag=n-1;
		else {
			while(L<=R){
				int mid=(L+R)>>1;
//				printf("%d %d %d\n",L,R,mid);
				if(query(L,mid)==0) {//0 isn't in [L,mid]
					L=mid+1;
				}else{
					R=mid-1;
				}
			}
			flag=L;
//			cout<<flag<<endl;
		}
		L=flag,R=flag;
		int t=1;
		while(t<n&&L>=0&&R<=n-1){
//			printf("%d %d\n",L,R);
			if(L==0||R<=n-2&&query(L,R+1)==t+1){
				v[R+1]=t;
				t++,R++;
				continue;
			}else{
				v[L-1]=t;
				t++,L--;
				continue;
			}
		}//O(logn) find 0
		//checked.
		return v;
	}//checked. 5pts
	
	
//	pt();
//	for(auto i:v){
//		cout<<i<<' ';
//	}
//	cout<<endl;
//	
	return v;
}

