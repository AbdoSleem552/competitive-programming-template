// -----------------------------------------------------------------------------
// GCC Pragma Optimizations (The "Constant Factor" Cheat)
// 
// WHEN TO USE:
// - You have a tight Time Limit and your complexity is correct, but you get TLE.
// - Your code relies heavily on raw arrays, vectors, simple loops, or bitwise ops.
// - You need hardware vectorization (SIMD) for heavy math loops.
// 
// WHEN TO AVOID:
// - If your code uses heavily branching logic, recursion, or complex data 
//   structures (like std::set / std::map), pragmas can actually make it SLOWER 
//   by generating bloated code.
// - On platforms that don't support the target architecture (avx2), it might 
//   cause a Runtime Error (though almost all modern platforms like Codeforces 
//   and AtCoder support it).
// -----------------------------------------------------------------------------

// Place these at the absolute top of your C++ file, BEFORE any #include statements.
#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
