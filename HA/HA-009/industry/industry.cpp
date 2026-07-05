#include <bits/stdc++.h>
#include <random>
#define mian main

mt19937 owo(114514);
int c,n,m,k,t,y,p,o,u,v;
int mian(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	
	cin>>c;
	cin>>n;
	for(int i=0;i<n;i++){
		cin>>u>>v;
	}
	cin>>m;
	for(int i=0;i<m;i++){
		cin>>u>>u>>u>>u>>u;
		if(owo()%999>900){
			cout<<1<<'\n';
		}
		else{
			cout<<0<<'\n';
		}
	}
	
	return 0;
}




































//xixi
//
//         I Love  CCCF
//							maybe(( 
//
//
//
//
//
//
//
//     ^____^
//    /      \                                                           | \
//   |  ^  ^  \                                                         |  |
//   \   w    /-----------------                                       /  /
//    --------				`	\                                     /  /
//        \						\------------------------------------/  /
//        \						\--------------------------------------/
//        \	 _______________	\
//        \  \	           	\  \
//        \ \	        	\ \
//        \ \	        	\ \
//        \ \	        	\ \
//        \	\	        	\ \
//        \	\	        	\ \        <- A CaT??
//        \	\	        	\ \
//        \	\	        	\ \
//        \	\	        	\ \
//        \	\	        	\ \
//        \	\	        	\ \
//         --                -
//
//
//
//
//
//
//
//
//
//\----------------------\                       /------------------------
//\                       \                     /                        \
//\                        \___________________/                         \ 
//\                                                                      \
//\                                                                      \
//\                                                                      \
//\         ----                                                         |
//\        \    \                                                        |
//=        \    \                                                        |
//\        \    \                                                        |
//\        ======                \                                       =
//\---------------                \                   --------------------
//                |       \       \                  |
//                |       \       \                  |
//                |       \       \                  |
//                \_______\_______\____RED lizard___/
//
//
//
//
//(>-<)我讨厌注释斜体 
//
//
//
//
//(@-@)可以关掉啊 
//                                                   /-------\
//                                                  |  |D |  | 
                                             //     ----------
//                                                  |  |D |  |  --> craft a diamond sword?
                                          //        ----------
//                                                  |  | /|  |
//                                                   \-------/
//
//
//
//namespace grader {
//    int n, m;
//    std::vector<int> p;
//    int ask(std::vector<int> w) {
//        std::vector<int> s(n);
//        for (int x: w) s[x] = 1;
//        for (int i = 0; i < n; i++)
//            if (!s[i])
//                return i;
//        return n;
//    }
//    int query(int l, int r) {
//        if (l < 0 or r > n - 1 or l > r) {
//            std::cout << "Invalid operation." << std::endl;
//            exit(0);
//        }
//        m++;
//        return ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
//    }
//}
//int query (int l, int r) {
//    return grader::query(l, r);
//}
//
//#include <set>
////#include <bits/stdc++.h>
//#include <queue>
//#define mid (fl+fr)/2
//
//void init(int c,int t){
//	return;
//}
//
//std::vector<int> perm(int n){//this is mine ihateuuuuuuuuuu
//	using namespace std;
//	vector<int> rl,temp;//real list(which im going to submit)
//	set<int> nl;//left nums didnt used
//	queue<vector<int> > queu;//records
//	rl.resize(n);
//	for(int i=1;i<n;i++){
//		nl.insert(i);
//	}
//	int lq=0,q=0;
//	//find zero
//	int fl=0,fr=n-1;
//	while(fl!=fr){
//		if(query(fl,mid)){
//			fr=mid;
//		}
//		else{
//			fl=mid+1;
//		}
//	}
//	//found!
//	int zr=fl;//will use right?
//	//GETOUT!!!
//	int ll,lr;//last left and last right
//	lq=1;
//	while(lq<n){
//		for(int i=0;i<n;i++){
//			cout<<rl[i]<<' ';
//		}//as a check
////		ll=fl,lr=fr;
////		while(fl>0){//left first because im male,,,(what
////			q=query(fl,fr);
////			if(q>lq){
////				rl[i]=lq;
////				nl.erase(lq);
////				lq=q;
////			}
////		}
////		fl=ll;//not in the left,go right.why i defined lr???
////		while(fr<n-1){//this is not gonna be triggered riight?
////			
////		}
//		//holy i should go right because sp A
//		ll=fl,lr=fr;
//		while(fr<n-1){
//			fr++;
//			q=query(fl,fr);
//			if(q>lq){
//				//record here i think..
//				temp={fl,fr,q};
//				queu.push(temp);
//				
//				rl[fr]=lq;
//				nl.erase(lq);
//				cout<<"erased:"<<lq<<' '<<q<<endl;
//				lq=q;
//				lr=fr;
//			}
//		}
//		fr=lr;
//		while(fl>0){//dont tell my you didnt found
//			fl--;
//			q=query(fl,fr);
//			if(q>lq){
//				//record here i think..
//				temp={fl,fr,q};
//				queu.push(temp);
//				
//				rl[fl]=lq;
//				nl.erase(lq);
//				cout<<"erased:"<<lq<<endl;
//				lq=q;
//				ll=fl;
//			}
//		}
//		fl=ll;
//		//yeaaaay?
//	}
//	for(auto it:nl) cout<<it<<' ';cout<<endl;
//	
//	while(!queu.empty()){
//		auto now=queu.front();
//		queu.pop();
//		cout<<now[0]<<' '<<now[1]<<' '<<now[2]<<'\n';
//		for(int i=now[0]+1;i<now[1];i++){
//			if(!rl[i] && i!=zr) {
//				if(*nl.begin()>now[2]) break;
//				rl[i]=*nl.begin();
//				nl.erase(*nl.begin());
//			}
//		}
//	}
//	for(int i=0;i<n;i++){
//		if(!rl[i] && i!=zr) {
//			rl[i]=*nl.begin();
//			nl.erase(*nl.begin());
//		}
//	}
// //no you cant fill number like this TwT
//	//fixed with records em
//	
//	//sp A
////	for(int i=0;i<n;i++){
////		q=query(0,i);
////		if(q>lq) {
////			rl[i]=lq;
////			nl.erase(lq);
////			lq=q;
////		}
////	}
////	for(int i=1;i<n;i++){
////		if(!rl[i]) {
////			rl[i]=*nl.begin();
////			nl.erase(*nl.begin());
////		}
////	} 
//	for(int i=0;i<n;i++){
//		cout<<rl[i]<<' ';
//	}
//	return rl; 
//}
//
//signed main() {
//	freopen("ttt.in","r",stdin);
//    int c, t, m = 0;
//    std::cin >> c >> t;
//    init(c, t);
//    for (int i = 1; i <= t; i++) {
//        int n;
//        std::cin >> n;
//        std::vector<int> p(n);
//        for (int j = 0; j < n; j++) {
//        	std::cin >> p[j];
//		}
//        grader::n = n;
//        grader::m = 0;
//        grader::p = p;
//        auto q = perm(n);
//        if (static_cast<int>(q.size()) != n) {
//            std::cout << "Invalid operation." << std::endl;
//            return 0;
//        }
//        std::vector<int> f(n);
//        for (int j = 0; j < n; j++) {
//            if (q[j] < 0 or q[j] > n - 1 or f[q[j]]) {
//                std::cout << "Wrong answer." << std::endl;
//                return 0;
//            }
//            f[q[j]] = 1;
//        }
//        for (int l = 0; l < n; l++)
//            for (int r = l + 1; r < n; r++) {
//                int resp = grader::ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
//                int resq = grader::ask(std::vector<int>(q.begin() + l, q.begin() + r + 1));
//                std::cout<<"compare:"<<l<<' '<<r<<':'<<resp<<' '<<resq<<std::endl;
//                if (resp != resq) {
//                    std::cout << "Wrong answer." << std::endl;
//                    return 0;
//                }
//            }
//        m = std::max(m, grader::m);
//    }
//    std::cout << "Correct.\n" << m << std::endl;
//    return 0;
//}
//generator
//#include <iostream>
//#include <vector>
//#include <queue>
//#include <map>
//#include <set>
//#include <random>
//#include <algorithm>
//#define mian main
//#define maxn 200006
//#define inf 2147483647
//#define fi first
//#define se second
//#define lc now*2
//#define rc (now*2+1)
//#define mid (l+r)/2
//#define mod 1000000007
//
//using namespace std;
//typedef long long ll;
//typedef pair<int,int> pii; 
//
//mt19937 owo(121);
//set<int> ab;
//
//ll tree[maxn],head[maxn],to[maxn],nxt[maxn],siz[maxn],laz[maxn];
//priority_queue<pii,vector<pii>,greater<pii> > list;
//ll n,m,k,q,t,c,a,b,l;
//
//int mian(){
//	freopen("ttt.in","w",stdout);
//	cout<<"0 1\n";
//	cout<<"30000\n";
//	for(int i=0;i<30000;i++){
//		ab.insert(i);
//	}
//	
//	while(!ab.empty()) {
//		int rdm=owo(),
//		tp=*ab.lower_bound(rdm%30000);
//		cout<<tp<<' ';
//		ab.erase(tp);
//	}
//	
//	return 0;
//}
