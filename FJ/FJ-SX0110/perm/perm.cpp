#include "perm.h"

void init(int c, int t) {
    return;
}
/*
43 29 30 31 26 27 28 32 33 34 35 07 06 08 09 10 0 03 04 05 12 13 14 15 16 17 18 19 20 01 21 22 23 24 25 36 37 38 39 40 41 45 46 47 48 49 51 52 53 54 55 56 57 58 59 60 61 62 63 64 65 66 67 68 69 70 71 72 73 74 02 75 76 77 78 79 80 81 82 83 84 85 86 87 88 89 90 91 92 93 94 95 96 11 97 98 42 44 99 50 
72 29 40 61 26 75 28 98 33 60 86 95 06 20 17 54 0 63 46 65 89 49 16 32 39 74 59 07 41 01 81 91 44 08 05 12 35 80 88 36 68 73 21 10 23 40 43 92 18 38 30 19 03 96 79 25 15 22 94 85 37 13 09 55 76 82 69 14 77 84 02 53 52 51 34 71 62 56 57 27 97 70 47 87 66 31 90 58 24 45 99 48 64 11 78 67 42 83 93 50


*/
std::vector<int> perm(int n) {
    int l=0,r=n-1;
    while(l<r){
		int mid=l+r>>1;
		int op=query(l,mid);
		if(op>=1)r=mid;
		else l=mid+1;
	}
	int a[n+5]={0},nxt[n+5],bef[n+5];
	for(int i=0;i<n;i++)a[i]=n,nxt[i]=bef[i]=i;
	a[l]=0;
	nxt[n]=n;
	nxt[l]=l+1;
	bef[l]=l-1;
	int L=l,R=l;
//	cout<<"0 is on "<<l<<"\n";
	for(int i=1;i<n-1;i++){
		int flag=0;
		if(L==0&&R==n-1){
			int pp=i;
			for(int j=1;j<R;j++){
				if(a[j]==n)a[j]=pp++;
			}
			break;
		}
		if(!L)flag=1;
		else if(R==n-1)flag=-1;
		else{
			int op=query(0,R);
			if(op>i)flag=-1;
			else flag=1;
		}
		int op=0;
		if(flag==1){
			
			int l=R+1,r=n-1;
			//cout<<l<<' '<<r<<"\n";
		//	cout<<n<<"!2\n";
			while(l<r){
				int mid=l+r>>1;
				op=query(L,mid);
				if(op>i)r=mid;
				else l=mid+1;
			}
		//	cout<<n<<"1.5!\n";
			a[l]=i;
			nxt[l]=nxt[l+1];
			if(l)bef[l]=bef[l-1];
			R=l;
			op=query(L,R);
		//	cout<<n<<"1!\n";
	//		cout<<i<<" is in "<<l<<"\n";
			if(op>i+1){
				int pp=i+1;
				for(int j=nxt[L];j<R&&pp<op;j=nxt[j]){
					if(a[j]==n){
						a[j]=pp++;
						nxt[j]=nxt[j+1];
						bef[j]=bef[j-1];
		//				cout<<pp-1<<" is in "<<j<<"\n";
					}
					if(nxt[j]==j)j++;
					
				}
				i=op-1;
			}
	//		cout<<n<<"!\n";
		}
		else{
			
			int l=0,r=L-1;
			while(l<r){
				int mid=l+r+1>>1;
				op=query(mid,R);
	//			cout<<mid<<"->"<<R<<" is "<<op<<"\n"; 
				if(op>i)l=mid;
				else r=mid-1;
			}
			L=l;
			a[l]=i;
			op=query(L,R);
	//		cout<<i<<" is in "<<l<<"\n";
			if(op>i+1){
				int pp=i+1;
				for(int j=nxt[L];j<R&&pp<op;j=nxt[j]){
					if(a[j]==n){
						a[j]=pp++;
						nxt[j]=nxt[j+1];
						bef[j]=bef[j-1];
		//				cout<<pp-1<<" is in "<<j<<"\n";
					}
					if(nxt[j]==j)j++;
					
				}
				i=op-1;
			}
		}
//		cout<<n<<"\n";
	//	cout<<"Now "<<L<<' '<<R<<"\n";
	}
//	cout<<n<<"\n";
	for(int i=0;i<n;i++)if(a[i]==n)a[i]=n-1;
	std::vector<int> ans;
//	cout<<n<<'\n';
//	for(int i=0;i<n;i++)cout<<a[i]<<" ";
//	cout<<"\n";
	for(int i=0;i<n;i++)ans.push_back(a[i]);
	return ans;
}
