#include<bits/stdc++.h>
//#include "perm.h"
//using namespace std;

//int p[100010];
//int n;

//int query(int l, int r){
//	int minn = INT_MAX;
////	int minnn = INT_MAX;
//	for(int i = 0; i < l; i++){
//		minn = min(p[i], minn);
////		minnn = min(b[i], minnn);
//	}
//	for(int i = r+1; i < n; i++){
//		minn = min(p[i], minn);
////		minnn = min(b[i], minnn);
//	}
//	return minn;
//}

struct o{
	int num;
	int l, r;
	int f;
};

bool cmp(o q, o p){
	return q.num < p.num;
}

std::vector<int> perm(int n) {
	bool v[n+5];
	std::vector<int> t(n, 0);
	for(int i = 0; i < n; i++){
		v[i] = 0;
		t[i] = -1;
	}
	v[n] = 1;
	int l1, r1, l2, r2;
	l1 = 0;
	l2 = 1;
	r1 = n-2;
	r2 = n-1;
	bool f1, f2;
	f1 = f2 = 0;
	while((l2 <= r2 && r1 >= l1)){
		int mid;
		mid = query(l1, r1);
		if(v[mid] == 0 && mid >= 0 && mid < n && f1 == 0){
			t[r1+1] = mid;
			v[mid] = 1;
		}
		if (mid == 0){
			f1 = 1;
		}
		mid = query(l2, r2);
		if(v[mid] == 0 && mid >= 0 && mid < n && f2 == 0){
			t[l2-1] = mid;
			v[mid] = 1;
		}
		if(mid == 0){
			f2 = 1;
		}
		if(f1 == f2 && f1 == 1){
			break;
		}
		if(f2 == 0)l2++;
		if(f1 == 0)r1--;
	}


	int mid = l2-1;
	std::vector<std::pair<int, int> > m;
	for(int i = 0; i < n; i++){
		if(t[i] != -1)m.push_back(std::make_pair(i, t[i]));
	}
	std::vector<o> qj;
	for(int i = 1; i < m.size(); i++){
		int f;
		if(m[i].first <= mid){
			f = 1;
		}else{
			f = 2;
		}
		qj.push_back( (o) {
			std::max(m[i].second, m[i-1].second), m[i-1].first, m[i].first, f
		});
	}
	sort(qj.begin(), qj.end(), cmp);


	int ats[n+5];
	int cnt = -1;
	for(int i = n-1; i > 0; i--){
		if(v[i] == 0){
			ats[++cnt] = i;
		}
	}


	for(auto i : qj){
		if(i.f == 1){
			for(int j = i.r-1; j > i.l; j--){
				t[j] = ats[cnt--];
			}
		}else{
			for(int j = i.l+1; j < i.r; j++){
				t[j] = ats[cnt--];
			}
		}
	}
	qj.clear();
	return t;
}


void init(int c, int t){
//	while(T--){
//		cin>>n;
//
//		//------------------------------
//		for(int i = 0; i < n; i++){
//			cin>>p[i];
//		}
//		//------------------------------
//
//		vector<int> pp = perm(n);
//		for(int i = 0; i < n; i++){
//			cout<<pp[i]<<" ";
//		}
//		cout<<endl;
//	}
	return ;
}


//int main(){
//	int c, T;
//	cin>>c>>T;
//	init(c, T);
//	return 0;
//}
/*
0 1
100
53 37 40 42 41 47 2 98 11 99 86 0 52 5 67 12 29 94 73 66 70 7 43 58 81 77 39 36 30 15 95 62 61 34 75 1 79 65 51 35 83 38 31 50 16 4 91 3 8 6 90 13 17 63 72 82 32 57 64 10 44 71 80 9 24 68 33 97 19 88 25 21 87 74 23 93 46 18 89 60 28 26 78 49 45 55 92 54 27 85 84 59 22 76 48 69 56 96 14 20
100
53 37 40 42 41 47 2 98 11 99 86 0 52 5 67 12 29 94 73 66 70 7 43 58 81 77 39 36 30 15 95 62 61 34 75 1 79 65 51 35 83 38 31 50 16 4 91 3 8 6 90 13 17 63 72 82 32 57 64 10 44 71 80 9 24 68 33 97 19 88 25 21 87 74 23 93 46 18 89 60 28 26 78 49 45 55 92 54 27 85 84 59 22 76 48 69 56 96 14 20
53 37 99 97 95 93 2 90 88 86 84 0 81 79 77 75 73 71 69 67 65 63 61 59 57 55 52 50 48 46 44 42 40 38 35 1 32 31 29 27 25 23 21 18 16 13 11 3 7 6 4 5 8 10 12 15 17 19 22 24 26 28 30 9 33 34 36 39 41 43 45 47 49 51 54 56 58 60 62 64 66 68 70 72 74 76 78 80 82 83 85 87 89 91 92 94 96 98 14 20
53 37 99 98 97 96 2 34 33 32 31 0 4 5 7 8 10 11 12 13 15 16 17 18 19 21 22 23 24 25 26 27 28 29 30 1 35 36 38 39 40 41 42 43 44 45 46 3 47 6 48 49 50 51 52 54 55 56 57 58 59 60 61 9 62 63 64 65 66 67 68 69 70 71 72 73 74 75 76 77 78 79 80 81 82 83 84 85 86 87 88 89 90 91 92 93 94 95 14 20
*/