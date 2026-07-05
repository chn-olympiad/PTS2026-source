/*
zuo wen TV
hai hao NOIP yi tuo shi ee
bu ran tiao lou lou le
bu zhi dao T1 ? pts
T2T3 0+0
dian ji shu ru wen zi
san da SX yan su zhui ji
dududududada
prepare whk le zhe xia
xiang xin di si qiang()
*/
#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int testcasenumberofperm = 0;
void init(int c, int t) {
    testcasenumberofperm = c;
    return;
}
vector<int> perm(int n) {
    // printf("debug %d\n",n);
    set<int> st;
    stack<int> ept;
    for(int i = 0; i < n; i++) st.insert(i);
    vector<int> ans(n,-1);
    if(9<=testcasenumberofperm&&testcasenumberofperm<=10){
    	ans[0] = 1;
    	// for(auto v : ans) printf("%d ",v);puts("");
    	for(int i = 1,pre = 1; i < n; i++){
    	    int x = query(0,i);
    	    if(x!=pre) ans[i] = x;
    	    pre = x;
    	}
    	// for(auto v : ans) printf("%d ",v);puts("");
    	for(int i = 0; i < n; i++){
    	    if(ans[i]!=-1){
    	         //printf("note:ans[%d] = %d\n",i,ans[i]);
    	        // ans[i] = ans[i]-1;
    	        // st.erase(ans[i]);
    	        int X = ans[i];
    	        int j = i;
    	        while(j>=0&&(j==i||ans[j]==-1)){
    	             //printf("sxh-1\n");
    	            auto it = st.begin();
    	            // printf("chk pos = %d[st=>%d]\n",j,(*it));
    	            if((*it)<X) ans[j] = (*it),st.erase(it);
    	            else {break;}
    	            j--;
    	        }
    	        if(!st.empty()){
    	            auto it = (st.begin());
    	            while((*it)<X){
    	             //printf("sxh-2(%d)\n",(*it));
    	                // printf("still need insert (%d)\n",(*it));
						int x = ept.top();ept.pop();
    	                // printf("set at %d\n",x);
    	                    ans[x] = (*it);st.erase(it);
    	                    if(st.empty()) break;
    	                    it = (st.begin());
                    }
                	//puts("JB?");
                }
                while(j>=0&&(j==i||ans[j]==-1)){
                	//printf("sxh-3\n");
                	// printf("pos %d is empty\n",j);
                    ept.push(j),j--;
                }
                // while(j>=0&&(j==i||ans[j]==-1)){
                //     auto it = st.lower_bound(ans[i]-1);
                //     int x = -2;
                //     if(it==st.begin()) x = (*(--st.end()));
                //     else x = (*(--it));
                //     printf("ans[%lld] <- %lld\n",j,x);
                //     st.erase(x);
                //     ans[j] = x;
                //     j--;
                // }
                //while(j!=i){
                //    j++;
                //}

            }
        }
        //for(auto v : ans) printf("%d ",v);puts("");
        return ans;
    } else if(11<=testcasenumberofperm&&testcasenumberofperm<=12){
		int L = 0,R = n-1,spo = n;
		while(L<=R){
			int mid = ((L+R)>>1);
			if(query(0,mid)>=1) spo = mid,R = mid-1;
			else L = mid+1;
		}
		ans[spo] = 0,st.erase(0);
		int cur = 1,pos[2] = {spo,spo};
		while(!st.empty()){
			if(cur==1){
				int x = query(pos[0],n-1);
				while(!st.empty()&&(*st.begin())<x){
					ans[++pos[1]] = (*st.begin());
					st.erase(ans[pos[1]]);
				}
				cur^=1;
			} else {
				int x = query(0,pos[1]);
				while(!st.empty()&&(*st.begin())<x){
					ans[--pos[0]] = (*st.begin());
					st.erase(ans[pos[0]]);
				}
				cur^=1;
			}
		}
        // for(auto v : ans) printf("%d ",v);puts("");
		return ans;
	} else /*if(testcasenumberofperm<=3)*/{
		int cjb[20][20],vis[20];
		for(int x = 0; x < n; x++) for(int y = x; y < n ;y++){
			cjb[x][y] = query(x,y);
            // printf("cjb[%d][%d] = %d\n",x,y,cjb[x][y]);
		}
		for(int i = 0; i < n; i++) ans[i] = i;
		do{
			bool flag = true;
			for(int x = 0; x < n; x++){
				for(int i = 0; i <= n; i++) vis[i] = false;
				int s = 0;
				for(int y = x; y < n; y++){
					vis[ans[y]] = true;
					while(vis[s]) s++;
					// printf("[%d][%d]=>%d ",x,y,s);
					flag&=(s==cjb[x][y]);
				}
			}
			if(flag) break;
        	// for(auto v : ans) printf("%d ",v);puts("");
		} while(next_permutation(ans.begin(),ans.begin()+n));
        // for(auto v : ans) printf("%d ",v);puts("");
		return ans;
	}
}

//
// namespace grader {
//     int n, m;
//     std::vector<int> p;
//     int ask(std::vector<int> w) {
//         std::vector<int> s(n);
//         for (int x: w) s[x] = 1;
//         for (int i = 0; i < n; i++)
//             if (!s[i])
//                 return i;
//         return n;
//     }
//     int query(int l, int r) {
//         if (l < 0 or r > n - 1 or l > r) {
//             std::cout << "Invalid operation." << std::endl;
//             exit(0);
//         }
//         m++;
//         return ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
//     }
// }
// int query (int l, int r) {
//     return grader::query(l, r);
// }

// signed main() {
//     // freopen("txt.txt","r",stdin);
// ;    int c, t, m = 0;
//     std::cin >> c >> t;
//     init(c, t);
//     for (int i = 1; i <= t; i++) {
//         int n;
//         // printf("debug solve number:%d\n",i);
//         std::cin >> n;
//         std::vector<int> p(n);
//         for (int j = 0; j < n; j++) std::cin >> p[j];
//         grader::n = n;
//         grader::m = 0;
//         grader::p = p;
//     // puts("debug?");
//         auto q = perm(n);
//      //puts("debug?");
//         if (static_cast<int>(q.size()) != n) {
//             std::cout << "Invalid operation." << std::endl;
//             return 0;
//         }
//         std::vector<int> f(n);
//         for (int j = 0; j < n; j++) {
//             if (q[j] < 0 or q[j] > n - 1 or f[q[j]]) {
//                 std::cout << "Wrong answer." << std::endl;
//                 return 0;
//             }
//             f[q[j]] = 1;
//         }
//         for (int l = 0; l < n; l++)
//             for (int r = l + 1; r < n; r++) {
//                 int resp = grader::ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
//                 int resq = grader::ask(std::vector<int>(q.begin() + l, q.begin() + r + 1));
//                 if (resp != resq) {
//                     std::cout << "Wrong answer." << std::endl;
//                     return 0;
//                 }
//             }
//         //  printf("testcase number %d:n = %d,m = %d\n",t,grader::n,grader::m);
//         if(testcasenumberofperm!=0&&grader::m>grader::n){
//             cout << "ERROR\n";
//             for(int j = 0; j < grader::n; j++) printf("%d ",p[j]);
//             exit(0);
//         }
//         if(testcasenumberofperm==0&&grader::m>100){
//             cout << "ERROR\n";
//             for(int j = 0; j < grader::n; j++) printf("%d ",p[j]);
//             exit(0);
//         }
//         m = std::max(m, grader::m);
//     }
//     std::cout << "Correct.\n" << m << std::endl;
//     return 0;
// }
