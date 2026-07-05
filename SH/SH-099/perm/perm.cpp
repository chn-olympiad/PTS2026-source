#include<bits/stdc++.h>
#include "perm.h"
void init(int c, int t){
	//Happy AFO
	//first jiaohu in my life
	//I have solved it 
	//but how to run it?
	//I might CE and get 0 points
	//how to use the compile order???????
	//why /usr/bin/ld: /tmp/ccF6oAjo.o: in function `perm(int)':......????
	//now, the last hour in my 7-year career
	//in fact not so long
	//std::set?
    return;
}
std::vector<int> perm(int n){
    int x[30009],y[30009],ans[30009],re[30009],l[30009],pos=0;
    for(int i=0;i<=n;i++) re[i]=-1;
    for(int i=0;i<=n;i++) ans[i]=-1;
    x[0]=n;
    for(int i=1;i<n;i++){
		x[i]=query(i,n-1);
		if(x[i]<x[i-1]) ans[i-1]=x[i],re[x[i]]=i-1;
		if(x[i]==0){pos=i-1; break;}
	}
	int now=0;
	for(int i=n-1;i>=0;i--){
		while(x[now+1]>=i) now++;
		l[i]=now;
	}
	y[n-1]=n;
	for(int i=n-2;i>=pos;i--){
		y[i]=query(0,i);
		if(y[i]<y[i+1]) ans[i+1]=y[i],re[y[i]]=i+1;
	}
	std::set<int> s;
	for(int i=0;i<n;i++)
		if(ans[i]==-1) s.insert(i);
	for(int i=0;i<n;i++){
		if(re[i]!=-1) continue;
		int res=*upper_bound(s.begin(),s.end(),l[i]);
		ans[res]=i;
		s.erase(res);
	}
	std::vector<int> op;
	for(int i=0;i<n;i++) op.push_back(ans[i]);
    return op;
}
