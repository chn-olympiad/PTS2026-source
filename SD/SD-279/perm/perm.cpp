//From richest to perm!
#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
const int maxn=301005;
//孤注一掷！！！！！！
int a[maxn];
int b[maxn];
int f[maxn];
vector <int> p;
struct finalchanges {
	int op, wei;
};
vector <finalchanges> fcs; 
bool cmp(finalchanges f1, finalchanges f2) {
	return p[f1.wei]>p[f2.wei];
}
finalchanges newfinalchanges(int opp, int weii) {
	finalchanges res;
	res.op=opp;
	res.wei=weii;
	return res;
}
void init(int c, int t) {
    return;
}
//轮椅、胞宫 
//int aska(int i, int n) {
//    return query(i+1, n-1);
//    //min in [0, i]
//}
//int askb(int i) {
//    return query(0, i-1);
//    //query == mex
//    //min in [i, n)
//}
vector<int> perm(int n) {
    memset(a, 0, sizeof(a));//多测不清空，爆零两行泪！！！ 
    memset(b, 0, sizeof(b));//清空不彻底，爆零两行泪！！！ 
    memset(f, 0, sizeof(f));
    b[n-1]=query(0, n-2);
    a[0]=query(1, n-1);
    fcs.resize(0);
    //清初顺序倒，爆零两行泪！！！ 
    //老天保佑金山银山全都有！！！
	//老天保佑不畏江湖龙虎斗！！！
	//老天保佑天地聚子山海合女启我心胸宽我时空！！！！！！
	//此路向死，或向——远方！！！！！！！！！！！！ 
//    query(0, 3);
//    query(3, 4);
//    query(1, 5);
//    query(3, 5);
//   return std::vector<int>{4, 2, 3, 5, 0, 1};
    int i=1;
    for(; i<n-1; i++) {
        a[i]=query(i+1, n-1);
        if(!a[i]) break;
    }
    int ly=i;
	for(; i<(((n>=60)&&(ly<n-8))?(n-8):(n-1)); i++) {
        b[i]=query(0, i-1);
    }//以防万一！ 
	if((n>=60)&&(ly<n-8)) {
        b[n-8]=query(0, n-9);
        b[n-6]=query(0, n-7);
        if(b[n-8]^b[n-6]) b[n-7]=query(0, n-8);
        else b[n-7]=b[n-8];
        b[n-4]=query(0, n-5);
        if(b[n-6]^b[n-4]) b[n-5]=query(0, n-6);
        else b[n-5]=b[n-6];
        b[n-2]=query(0, n-3);
        if(b[n-4]^b[n-2]) b[n-3]=query(0, n-4);
        else b[n-3]=b[n-4];
	} 
    //n: 100
    //n+1: 93.5
    p.resize(n); 
    for(int i=0; i<n; i++) p[i]=-1; //调试用的 ×有神用 √
	//
	vector <int> r;
    r.resize(0); //多测不清空，爆零两行泪！！！
    p[0]=a[0];
    f[p[0]]=1;
    fcs.emplace_back(newfinalchanges(0, 0));
    int cnts=0;
    for(int i=1; i<n; i++) {
        if(a[i]^a[i-1]) {
        	p[i]=a[i], f[p[i]]=1;
        	fcs.emplace_back(newfinalchanges(0, i));
			cnts++;
		}
    }
    p[n-1]=b[n-1];
    f[p[n-1]]=1;
	fcs.emplace_back(newfinalchanges(1, n-1));
    for(int i=n-2; i>=0; i--) {
        if(b[i]^b[i+1]) {
        	p[i]=b[i], f[p[i]]=1;
			fcs.emplace_back(newfinalchanges(1, i));
			cnts++;
		}
    }
    sort(fcs.begin(), fcs.end(), cmp);
//    for(int i=0; i<n; i++) {
//    	cerr << a[i] << " ";
//	}
//	cerr << endl; 
//    for(int i=0; i<n; i++) {
//    	cerr << b[i] << " ";
//	}
//	cerr << endl;
	for(int i=n-1; i>=0; i--) {
		if(!f[i]) r.emplace_back(i);
	}
//	for(auto x : r) cerr << x << " ";
//	cerr << endl; 
//	int j=0;
//	for(int i=0; i<n; i++) {
//		if(p[i]==-1) p[i]=r[j++];
//	}
//1. solve this problem WITHOUT finalchanges
//    for(int i=0; i<n; i++) {
//    	cerr << p[i] << " ";
//	}
//	cerr << endl;
	int prea=a[0], weizi=0;
	for(int i=0; i<cnts; i++) {
		finalchanges lx=fcs[i];
//		cerr << lx.op << " " << lx.wei << endl; 
		switch(lx.op) {
			case 0:
				for(int i=lx.wei+1; i<n; i++) {
					if(~p[i]) break;
					p[i]=r[weizi];
					weizi++;
				}
				break;
			default:
				for(int i=lx.wei-1; i>=0; i--) {
					if(~p[i]) break;
					p[i]=r[weizi];
					weizi++;
				}
				break;
		}
	} 
//	for(int i=1; i<ly; i++) {
//		//EZ
//		if(p[i]==-1) {
//			p[i]=r[weizi];
//			weizi++;
//		}
//	}
//	for(int i=n-1; i>ly; i--) {
//		//EZ
//		if(p[i]==-1) {
//			p[i]=r[weizi];
//			weizi++;
//		}
//	}
//    for(int i=0; i<n; i++) {
//    	cerr << p[i] << " ";
//	}
//	cerr << endl;
    return p;
}
//Task: If your file get O(n), You can gain 100 points;
//O(n) \sim O(n^2), 25 points;
//> O(n^2), 0 points.
/*
a----f
a-cd-f
ab de
5 < 6, yet?
615243
615 243
2 1
not have 1: 1
have 1 and not have 2: 2
have x and not have (x+1): x+1
have all: 7(NEVER BE ASK)
TARGET: O(n) ask DECIDE the permutation
O(2) ask 2 wall
abcdef
----  min(e, f)
// ---- min(a, f)(meaningless)
  ----min(a, b)
-     MIN(B, C, D, E, F)
   -- min(a, b, c, f)
a/f CAN BE KNOW
NOW...
425301
4XXXXX
4XXXX1
TARGET: restore ALL qzmin[i] && hzmin[i]
422200
000001
4XXXX0
0XXXX1
TG1: rebuild the perm on qzmin & hzmin
42XX01
423501?
000010
X00012
XX0012
XXX012
XXXX14
XXXXX6
dijian a[]
dizeng b[]
ask: min(a[x], b[y]) for n times
target: a[] & b[]
n: 3e4

1 p[0]=0:

a[x] is all 0

answer times: 2n ==> n-1 10pts

2 normal:

a[n-1] = b[0] = 0 alwaysly

you can jump some a[i]

a[i] in [0, a[i-1]]
a[i]=0: END!!!
a[i]!=0: b[i]=0!!!
ROUND IT FOR 100PTS!!!!!!! YES!!!

677 577
*/
//I can gain 100+0+0=100!!!!!!
//100+0+0 or 93.5+8+16?
/*我听到了【强运】的回响 
#include <bits/stdc++.h>
#include "perm.h"
double point_percent = 100.0;
int m;
namespace grader {
    int n, mm;
    std::vector<int> p;
    std::vector<int> p2;
    std::vector<int> p3;
    void thend(int throw_number) {
    	std::cout.precision(15);
        std::cout << "Final Point: " << point_percent*5.00/100 << std::endl;
        std::cout << "TN = 1: Invalid query operation;" << std::endl;
        std::cout << "TN = 2: Invalid answer's length;" << std::endl;
        std::cout << "TN = 3: Underflow answer;" << std::endl;
        std::cout << "TN = 4: Overflow answer;" << std::endl;
        std::cout << "TN = 5: Repeat answer;" << std::endl;
        std::cout << "TN = 6: Wrong answer;" << std::endl;
        std::cout << "TN = 7: Ask limit exceeded;" << std::endl;
        std::cout << "TN = 0: Correct answer." << std::endl;
        exit(throw_number);
    }
//    int ask(std::vector<int> w) {
//        std::vector<int> s(n);
//        for (int x: w) s[x] = 1;
//        for (int i = 0; i < n; i++)
//            if (!s[i])
//                return i;
//        return n;
//    }
    int query(int l, int r, int op) {
//    	if(op) std::cout << l << " " << r << std::endl; 
        if (l < 0 or r > n - 1 or l > r) {
            std::cout << "Invalid query operation." << std::endl;
            point_percent = 0;
            thend(1);
        }
        mm+=op;
        if(l==0 and r==n-1) return n;
        if(l==0) {
        	return p3[r+1]; 
		}
        if(r==n-1) {
        	return p2[l-1]; 
		}
        return std::min(p2[l-1], p3[r+1]);
        //ask(std::vector<int>(p.begin() + l, p.begin() + r + 1))
    }
}
int query (int l, int r) {
    return grader::query(l, r, 1);
}
signed main() {
    int c, t, k, lm;
    freopen("perm3-FF.in", "r", stdin);
    std::cin >> c >> t;
    if(c<=3) k=1, lm=100;
    else if(c<=8) k=2, lm=4950;
    else if(c<=20) k=3, lm=600000;
    else k=4, lm=2000000;
    init(c, t);
    for (int i = 1; i <= t; i++) {
        int n;
        std::cin >> n;
        std::vector<int> p(n);
        grader::p2.resize(n);
        grader::p3.resize(n);
        for (int j = 0; j < n; j++) std::cin >> p[j];
        grader::p2[0]=p[0];
		for (int j = 1; j < n; j++) grader::p2[j]=std::min(p[j], grader::p2[j-1]);
        grader::p3[n-1]=p[n-1];
		for (int j = n-2; j >= 0; j--) grader::p3[j]=std::min(p[j], grader::p3[j+1]);
        grader::n = n;
        grader::mm = 0;
        grader::p = p;
        auto q = perm(n);
        if (static_cast<int>(q.size()) != n) {
            std::cout << "Invalid answer's length." << std::endl;
            point_percent = 0;
            grader::thend(2);
        }
        std::vector<int> f(n);
        for (int j = 0; j < n; j++) {
            if (q[j] < 0) {
                std::cout << "Underflow answer in pos " << j << "." << std::endl;
                point_percent = 0;
                grader::thend(3);
            }
            if(q[j] > n - 1) {
                std::cout << "Overflow answer in pos " << j << "." << std::endl;
                point_percent = 0;
                grader::thend(4);
            }
            if(f[q[j]]) {
                std::cout << "Repeat answer in pos " << f[q[j]]-1 << " and " << j << "." << std::endl;
                point_percent = 0;
                grader::thend(5);
            }
            f[q[j]] = j+1;
        }
        for (int l = 0; l < n; l++)
            for (int r = l + 1; r < n; r++) {
                int resp = grader::query(l, r, 0);//grader::ask(std::vector<int>(p.begin() + l, p.begin() + r + 1));
                int resq = grader::query(l, r, 0);//grader::ask(std::vector<int>(q.begin() + l, q.begin() + r + 1));
                if (resp != resq) {
                    std::cout << "Wrong answer in zone [" << l << ", " << r << "]." << std::endl;
                    point_percent = 0;
                    grader::thend(6);
                }
            }
        m = std::max(m, grader::mm);
        if(m>lm) {
            std::cout << "Ask limit exceeded (" << m << " / " << lm << ")." << std::endl;
            point_percent = 0;
            grader::thend(7);
        }
    	std::cout << "Correct!!! Now, you has completedly passed the test(" << i << " / " << t << ")." << std::endl;
    }
    std::cout << "You are accepted!!! Congratuations!!!\n" << m << std::endl;
    if(k==1) {
        grader::thend(0);
    }
    if(k==2) {
        if(m<=100) grader::thend(0);
        if(m<=200) {
            point_percent -= std::sqrt(m-100)*2;
            grader::thend(0);
        }
        point_percent -= 20+std::sqrt(m-200)/1.7;
        grader::thend(0);
    }
    if(k==3) {
	    if(m<=30000) grader::thend(0);
	    if(m<=30015) {
	        point_percent -= 7*(m-30000)*20/(m*5-149991);
	        grader::thend(0);
	    }
	    if(m<=60000) {
	        point_percent -= 25+std::sqrt(m-30015)/7.0;
	        grader::thend(0);
	    }
	    point_percent -= 50+std::sqrt(m-60000)/25.0;
	    grader::thend(0);
	}
	if(m<=250000) grader::thend(0);
    if(m<=250025) {
        point_percent -= 10*(m-250000)*20/(m*5-2499976);
        grader::thend(0);
    }
    if(m<=500000) {
        point_percent -= 30+std::sqrt(m-250025)/10.0;
        grader::thend(0);
    }
	point_percent -= 60+std::cbrt(m-500000)/25.0;
	grader::thend(0); 
}
*/
