fun getInt(s: String): Pair<Long, Long> {
    val n = s.length
    var x = ""
    var y = ""

    var i = 2
    while (s[i] != ' ') {
        x += s[i]
        i++
    }

    val x_size = x.length

    for (j in 3 + x_size until n) {
        y += s[j]
    }

    return Pair(x.toLong(), y.toLong())
}

fun Check(x: Long, y: Long): Pair<Long, Long> {
    return Pair(maxOf(x, y), minOf(x, y))
}

fun main() {
    var max_val = 0L
    var min_val = 0L

    val n = readLine()!!.toInt()

    repeat(n) {
        val s = readLine()!!

        val p = getInt(s)
        val x = p.first
        val y = p.second

        val ch = s[0]

        if (ch == '+') {
            max_val = maxOf(max_val, Check(x, y).first)
            min_val = maxOf(min_val, Check(x, y).second)
        } else {
            if (maxOf(x, y) >= max_val && minOf(x, y) >= min_val) {
                println("YES")
            } else {
                println("NO")
            }
        }
    }
}