// 太神秘了
// 11:45 出去上厕所，遇见了 xz chb qqqaaazzz pigsyy vector 以及一中初三的一个女生？还去远看了一眼 KSCD_
// 怎么回来之后 T3 样例还改了，其实我就读了个题，甚至没读懂 
// 星图铺就的，未必是归途
// 但有人循着它，便不算迷路 
#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;

// 考虑说 k=3，有一个比较 ？？ 的做法，直接枚举三元组
// 三个都没有连边的显然要选，这样可以增加三条边
// 然后对于 1 换 2 的情况显然也是不亏的
// 但是这里是有可能会出现 1 换 2 重新换出来 3 个都没边的
// 所以感觉这东西要进行很多轮啊

// 发现如果换出来 3 个都没边的，那么这三条边对应的那个东西，肯定是不会再出现 1 换 2，因为它都是被换出来的边了 

int op,T;

void init(int c, int t) {
	op = c,T = t;
    return;
}

vector<int> rrres;
int vis[510][510]; // 是否有边 

void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    
    if(op >= 5 && op <= 7) 
    {
    	for(int i = 1;i <= n;i++)
	    	for(int j = i;j <= n;j++) vis[i][j] = 0;
	    rrres.clear();
	    for(int i = 0;i < m;i++) vis[min(u[i],v[i])][max(u[i],v[i])] = 1;
	    // 考虑直接三方枚举，如果存在就直接搞
		// 哇这个东西这么好写的吗
		
		// 虽然但是它假了，感觉多跑几遍就对了
		// 看上去跑的挺快的 
		int tot = m;
		// tot 表示答案总边数
		int ttt = 5;
		while(ttt--)
		{
			for(int x = 1;x <= n;x++)
				for(int y = x + 1;y <= n;y++)
					for(int z = y + 1;z <= n;z++)
						if(!vis[x][y] && !vis[y][z] && !vis[x][z])
						{
							tot += 3,vis[x][y] = vis[y][z] = vis[x][z] = 1;
							rrres.push_back(x);
							rrres.push_back(y);
							rrres.push_back(z);
						}
			for(int x = 1;x <= n;x++)
				for(int y = x + 1;y <= n;y++)
					for(int z = y + 1;z <= n;z++)
						if(vis[x][y] + vis[y][z] + vis[x][z] == 1) 
						{
							tot++;
							vis[x][y] ^= 1;
							vis[y][z] ^= 1;
							vis[x][z] ^= 1;
							rrres.push_back(x);
							rrres.push_back(y);
							rrres.push_back(z);
						}
			for(int x = 1;x <= n;x++)
				for(int y = x + 1;y <= n;y++)
					for(int z = y + 1;z <= n;z++)
						if(!vis[x][y] && !vis[y][z] && !vis[x][z])
						{
							tot += 3,vis[x][y] = vis[y][z] = vis[x][z] = 1;
							rrres.push_back(x);
							rrres.push_back(y);
							rrres.push_back(z);
						}
		}
//		cerr << tot << "\n"; 
		report(tot);
		for(int i = 0;i < rrres.size();i += 3)  invert(std::vector<int> {rrres[i],rrres[i + 1],rrres[i + 2]});
		return;
	}
	
	
	return;
} 
