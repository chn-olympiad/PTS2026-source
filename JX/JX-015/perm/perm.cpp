                                   #include "perm.h"
                                   #include<bits/stdc++.h>
                                   using namespace std;
const int N = 3e4 + 10;
int n,a[N],c[N][N],vis[N],dis[N],kis[N];
pair<int,int> p[N];
void init(int c, int t) {
    return;
}
int find(int i,int L,int R,int ll,int rr,int k) {
	 int l = L,r = R,ans = 0;
	 while(l <= r) {
		 int mid = (l + r + 1)/ 2;
		 int e = 0;
		 if(k == 1) {
			 if(query(mid,rr) == i) r = mid - 1,ans = mid;
			 else l = mid + 1;
		 } else {
			  if(query(ll,mid) == i) l = mid + 1,ans = mid;
			 else r = mid - 1;
		 }
 }
	 if(ans == 0) return -1;
	if(k == 1)
	  if(query(ans,rr) == i) return ans - 1;
	  else return -1;
	 else 
	  if(query(ll,ans) == i) return ans + 1;
	  else return -1;
}
std::vector<int> perm(int n) {
	vector<int> v(n);
	for(int i = 0; i <= n; i++) vis[i] = dis[i] = kis[i] = 0;
	int zer = 0;
	for(int i = 0; i < n; i++) {
		if(query(i,i) == 1) {
			zer = i,vis[0] = 1,v[i] = 0,dis[i] = 1;
			break;
		} 
	}
	
	  int l = zer,r = zer,ll = zer,rr = zer;
	 queue<int> q;
	for(int i = 1; i < n; i++) {
		ll = l,rr = r;
	  int j = find(i,0,l,l,r,1);
	 
	  if(j != -1 && dis[j] == 0) {
               
			v[j] = i,l = min(l,j),r = max(r,j ),vis[i] = 1,dis[j] = 1; 
		}
			
		 j = find(i,r,n - 1,l,r,2);
		if(j != -1 && dis[j] == 0) 
				 v[j] = i,l = min(l, j),r = max(r,j),vis[i] = 1,dis[j] = 1;
		
	if(vis[i] && (l != ll || r != rr)) {
		
        for(int j = l + 1; j <= ll - 1; j++) 
           q.push(j),kis[j] = 1;
        for(int j = rr + 1; j <= r - 1; j++) 
           q.push(j),kis[j] = 1;
       }
	} 
	for(int i = 0; i < n;i++) 
	if(!vis[i]) {
		if(dis[q.front()]) q.pop();
			dis[q.front()] = 1,v[q.front()] = i;
			q.pop();
		}
    return v;
}
/*
0 1
100
72 29 40 61 26 75 28 98 33 60 86 95 6 20 17 54 0 63 46 65 89 49 16 32 39 74 59 7 41 1 81 91 44 8 5 12 35 80 88 36 68 73 21 10 23 4 43 92 18 38 30 19 3 96 79 25 15 22 94 85 37 13 9 55 76 82 69 14 77 84 2 53 52 51 34 71 62 56 57 27 97 70 47 87 66 31 90 58 24 45 99 48 64 11 78 67 42 83 93 50

 */
