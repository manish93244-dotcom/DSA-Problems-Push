class Solution {
    /**
     * @param {number} n
     * @param {number} l
     * @param {number} r
     * @returns {number[]}
     */
    bitonicArray(n, l, r) {
        if (n < 3) return [-1];

        const maxSpan = r - l;
        const leftCnt = Math.max(1, (n - 1) - maxSpan);
        const rightCnt = (n - 1) - leftCnt;

        if (rightCnt < 1 || leftCnt > maxSpan) {
            return [-1];
        }

        const ans = new Array(n);
        let idx = 0;

        // Strictly increasing part before peak r
        for (let i = leftCnt; i >= 1; i--) {
            ans[idx++] = r - i;
        }

        // Peak
        ans[idx++] = r;

        // Strictly decreasing part after peak r
        for (let i = 1; i <= rightCnt; i++) {
            ans[idx++] = r - i;
        }

        return ans;
    }
}