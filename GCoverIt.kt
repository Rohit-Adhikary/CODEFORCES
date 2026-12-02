
import java.util.StringTokenizer

fun main() {
    val t = readLine()!!.toInt()

    repeat(t) {
        val (n, m) = readLine()!!.trim().split(" ").map { it.toInt() }

        val g = Array(n + 1) { mutableListOf<Int>() }

        repeat(m) {
            val (u, v) = readLine()!!.trim().split(" ").map { it.toInt() }

            g[u].add(v)
            g[v].add(u)
        }

        val vis = BooleanArray(n + 1)
        val color = Array(2) { mutableListOf<Int>() }

        val st = java.util.ArrayDeque<Pair<Int, Int>>()

        st.addLast(Pair(1, 0))
        vis[1] = true

        while (st.isNotEmpty()) {
            val (u, depth) = st.removeLast()

            color[depth % 2].add(u)

            for (v in g[u]) {
                if (!vis[v]) {
                    vis[v] = true
                    st.addLast(Pair(v, depth + 1))
                }
            }
        }

        val ans = if (color[0].size < color[1].size) {
            color[0]
        } else {
            color[1]
        }

        println(ans.size)
        println(ans.joinToString(" "))
    }
}
