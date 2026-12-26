class Solution {
    /**
     * @param {number[]} arr
     * @returns {number}
     */
    minDeques(arr) {
        const n = arr.length;
        if (n === 0) return 0;

        // Each deque is represented by [minVal, maxVal]
        const deques = [];

        for (let i = 0; i < n; i++) {
            const x = arr[i];

            let bestBackIdx = -1;
            let bestBackVal = -Infinity;

            let bestFrontIdx = -1;
            let bestFrontVal = Infinity;

            for (let j = 0; j < deques.length; j++) {
                const [mn, mx] = deques[j];
                if (mx < x && mx > bestBackVal) {
                    bestBackVal = mx;
                    bestBackIdx = j;
                }
                if (mn > x && mn < bestFrontVal) {
                    bestFrontVal = mn;
                    bestFrontIdx = j;
                }
            }

            if (bestBackIdx !== -1 && bestFrontIdx !== -1) {
                // Attach to whichever boundary is closer to x
                if (x - bestBackVal <= bestFrontVal - x) {
                    deques[bestBackIdx][1] = x;
                } else {
                    deques[bestFrontIdx][0] = x;
                }
            } else if (bestBackIdx !== -1) {
                deques[bestBackIdx][1] = x;
            } else if (bestFrontIdx !== -1) {
                deques[bestFrontIdx][0] = x;
            } else {
                deques.push([x, x]);
            }
        }

        return deques.length;
    }
}