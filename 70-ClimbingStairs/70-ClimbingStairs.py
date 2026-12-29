# Last updated: 12/29/2026, 5:37:41 PM
class Solution(object):
    def climbStairs(self, n):
        if n<3:
            return n
        ng=1
        pm=2
        for i in range(2,n):
            pm=ng+pm
            ng=pm-ng
        return pm
        