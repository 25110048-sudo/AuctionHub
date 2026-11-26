# AUCTIONHUB - ALGORITHM REFLECTION

## 1. Algorithm Selection and Real-World Justification

### A. Live Auction Monitor – Insertion Sort

Insertion Sort is suitable for the Live Auction Monitor because incoming bids are nearly sorted, meaning each new bid is usually slightly higher than the previous one. The algorithm performs efficiently on nearly sorted data, with a best-case time complexity of O(n) and a worst-case time complexity of O(n²). It can insert new bids into their correct positions with only a few movements.

### B. Top-K Bid Finder – Selection Sort

Selection Sort is appropriate for the Top-K Bid Finder because the system needs to identify the highest bids. It repeatedly selects the maximum element and places it at the beginning of the array. This algorithm uses O(1) extra space and has a time complexity of O(n²).

### C. Price Anomaly Validator – Interchange Sort

Interchange Sort is acceptable for the Price Anomaly Validator because the system only processes small batches of no more than 50 records. Its implementation is simple, making it easy to understand and verify. Although its time complexity is O(n²), the small dataset size makes its performance acceptable.

### D. Stabilization Detector – Bubble Sort

Bubble Sort with an early-stop mechanism is suitable for detecting whether a price stream has stabilized. The algorithm uses a swapped flag to determine whether any elements need to be exchanged during a complete pass. If no swaps occur, the data is already sorted, and the algorithm terminates early. Its best-case time complexity is O(n), while its worst-case complexity is O(n²).

### E. Full Historical Sorter – Quick Sort

Quick Sort is suitable for the Full Historical Sorter because it can efficiently process large datasets containing millions of bid records. Its average time complexity is O(n log n), making it significantly more efficient than simple quadratic sorting algorithms for large datasets. The Median-of-Three pivot strategy helps improve partition balance and reduce the likelihood of poor performance.

## 2. Quick Sort Runtime Measurement

The Quick Sort algorithm was tested using a dataset containing 100,000 randomly generated bid records.

**Test information:**

- Dataset size: 100,000 records
- Sorting algorithm: Quick Sort
- Pivot strategy: Median-of-Three
- Sorting order: Ascending by bid amount
- Secondary sorting key: Timestamp in ascending order

**Measured runtime:** [110] milliseconds.

**Sorting verification:** PASSED.

The program verified that all bid records were sorted correctly after Quick Sort finished.

## 3. Quick Sort Worst-Case Complexity

Quick Sort still has a worst-case time complexity of O(n²), even when using the Median-of-Three pivot strategy.

Median-of-Three selects the median value among the first, middle, and last elements as the pivot. This strategy usually produces more balanced partitions and reduces the probability of extremely unbalanced partitions.

However, it does not guarantee balanced partitions for every input dataset. Therefore, Quick Sort can still reach O(n²) in the worst case.

Its average time complexity remains O(n log n).

## 4. Conclusion

Through this project, I implemented and tested five sorting algorithms: Insertion Sort, Selection Sort, Interchange Sort, Bubble Sort, and Quick Sort.

Each algorithm has different strengths and is suitable for a specific real-world scenario. This project helped me understand how sorting algorithms work and how to choose an appropriate algorithm based on data characteristics and performance requirements.