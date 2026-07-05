#include <bits/stdc++.h>
#include "perm.h"

using namespace std;
int  a[31000];bool b[31000];
void init(int c, int t){
	return ;
}

vector<int> perm(int n){
    memset(&a,-1,sizeof(a));
	memset(&b,0 ,sizeof(b));
	for (int i=n-2;i>=1;i--){
		int k=query(0,i);
		for(int j=i+1;j<=n-1;j++)
			if (a[j]==-1&&!b[k]){
				a[j]=k;b[k]=true;
			}
	}
	for (int i=1;i<n-1;i++){
		int k=query(i,n-1);
		for (int j=0;j<i;j++)
			if (a[j]==-1&&!b[k]){
				a[j]=k;b[k]=true;
			}
	}
	for (int i=0;i<=n-1;i++){
		if (a[i]==-1){
            for (int j=n-1;j>=0;j--)
                if (b[j]==false){
                    a[i]=j;
                    b[j]=true;
                    break;
                }
		}
	}
	vector <int >ss(n);
	for (int i=0;i<=n-1;i++)
        ss[i]=a[i];
    return ss;
}
