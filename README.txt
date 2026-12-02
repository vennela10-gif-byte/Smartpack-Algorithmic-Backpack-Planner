SMARTPACK - SMART BACKPACK OPTIMIZATION WEBSITE

Files:
- index.html: Complete interactive website. HTML, CSS and JavaScript are included in one file.

How to run:
1. Extract smart_backpack_website.zip.
2. Open the extracted folder.
3. Double-click index.html.
4. It opens in your web browser. No internet connection or installation is required.

How to use:
1. Set backpack capacity.
2. Edit the sample items, remove an item, or add a new one.
3. Click "Run all algorithms".
4. Compare selected items, total weight, total value and measured runtime.

Academic note:
This is a browser-based interactive demonstration. The four algorithms are implemented in JavaScript to make the webpage work directly in a browser. Your original project implementation remains in C. This website is not yet calling the C executable. Runtime measurements are browser measurements and can vary between runs.

Model:
0/1 Knapsack: each item is either selected in full or not selected.
Brute force and divide-and-conquer are exponential-time exact methods.
Dynamic programming is exact and runs in O(nW) time for integer capacity W.
Greedy sorts by value/weight ratio and is a heuristic, not guaranteed optimal for 0/1 knapsack.
