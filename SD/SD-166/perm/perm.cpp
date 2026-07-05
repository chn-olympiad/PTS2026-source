# include <bits/stdc++.h>
# include "perm.h"

using namespace std;

void init (int c, int t) {
	return ;
}

const int N = 3e4 + 5;

bool vis[N];
vector <int> ans;
int rec[N];

vector <int> perm (int n) {
	ans.clear(); ans.resize(n);
	int tmp = 0, L = 1, R = n;
	
	while (L < R) {
		int mid = L + ((R - L) >> 1);
		int res = query (L - 1, mid - 1);
		if (res > 0) R = mid;
		else L = mid + 1;
	}
	
	vis[0] = 1; ans[L - 1] = 0; tmp = 1;
	
	while (tmp < n) {
		int l = 1, r = L - 1, rn = -1, res;
		
		while (l <= r) {
			int mid = l + ((r - l) >> 1);
			res = query (mid - 1, R - 1);
//			printf("CURLB: %d %d %d %d %d %d\n", l, r, L, R, tmp, rn);
			if (res > tmp) l = mid + 1, rn = mid, rec[rn] = res;
			else r = mid - 1;
//			printf("CURLA: %d %d %d %d %d %d\n", l, r, L, R, tmp, rn);
		}
		
//		printf("Left finished.\n");
		
		if (rn != -1) {
			ans[rn - 1] = tmp; vis[tmp] = 1;
			tmp ++; 
			if (rec[rn] > tmp) {
				for (int i = rn + 1; i <= n; ++i) {
					if (!ans[i - 1]) {
						ans[i - 1] = tmp; vis[tmp] = 1;
						tmp ++;
						if (tmp == rec[rn]) break;
					}
				}
			}
			
			L = rn;
			
			continue;
		}
		
		l = R + 1, r = n, rn = -1;
		
		while (l <= r) {
			int mid = l + ((r - l) >> 1);
			res = query (L - 1, mid - 1);
//			printf("CURR: %d %d %d %d %d %d\n", l, r, L, R, tmp, rn);
			if (res > tmp) r = mid - 1, rn = mid, rec[rn] = res;
			else l = mid + 1;
		}
		
		if (rn != -1) {
			ans[rn - 1] = tmp; vis[tmp] = 1;
			tmp ++; 
			if (rec[rn] > tmp) {
				for (int i = rn - 1; i >= 1; --i) {
					if (!ans[i - 1]) {
						ans[i - 1] = tmp; vis[tmp] = 1;
						tmp ++;
						if (tmp == rec[rn]) break;
					}
				}
			}
			
			R = rn;
			
			continue;
		}
	}
	
	return ans;
}

// freopen

// When I was young and lost,
// You showed up and had my doors unlocked
// Like threads, petals unfold,
// a red kawara-nadeshiko

// You have shown me - that I am still
// capable of caring - for some-one - else
// That I still bare - the same innocent - inside

// Cause now I know that
// Pain cannot define the past
// We are build to overcome endless mishaps
// You know it is not so bad

// When you are with me
// Cherish as long as we last
// Cause 'S' is not for Sayounara
// Let memories play back

// I knew I must step up
// You deserve the world - and more
// The truth is that you'd rather
// Spend our limited time together.

// Protection alone is not enough,
// Providing cannot fill an empty cup - thirsting for love,
// I questioned myself a lot - 

// What do I know about love?
// How can I recreate what I never had
// All I know is that I must
// keep you thriving
// If nutrient is what you lack
// I will water you with every drop of blood - I have

// But now I know that -
// Sacrifice is the easy path,
// My absence cannot ever change the fact
// I wanted the ve-ry best - for you, believe me
// Our thread in red can never be cut,
// And 'S' is not for Sayounara -
// Will you forgive me at last ?
