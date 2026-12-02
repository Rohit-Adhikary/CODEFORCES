import java.util.StringTokenizer

fun main() {
    val st = StringTokenizer(System.`in`.bufferedReader().readText())
    var n = st.nextToken().toLong()
    val k = st.nextToken().toLong()
    val kk = k.toInt()

    val v = LongArray(kk) { (it + 1).toLong() }
    val sb = StringBuilder()

    val sum = ((k + 1) * k) / 2
    if (n < sum) {
        sb.append("NO\n")
    } else if (n == sum) {
        sb.append("YES\n")
        for (i in 0 until kk) sb.append(v[i]).append(" ")
        sb.append("\n")
    } else {
        n -= sum
        var add = n / k
        for (i in 0 until kk) v[i] += add
        add = n % k

        var i = kk - 1
        while (add != 0L) {
            v[i] = v[i] + 1L
            add--
            i--
        }

        if (kk > 1 && (v[0] * 2) < v[1]) {
            v[kk - 1] = v[kk - 1] + 1L
            v[1] = v[1] - 1L
            var b = true
            for (j in 1 until kk) {
                if (v[j] <= 2 * v[j - 1]) {
                } else {
                    sb.append("NO\n")
                    b = false
                    break
                }
            }
            if (b) {
                sb.append("YES\n")
                for (j in 0 until kk) sb.append(v[j]).append(" ")
                sb.append("\n")
            }
        } else {
            sb.append("YES\n")
            for (j in 0 until kk) sb.append(v[j]).append(" ")
            sb.append("\n")
        }
    }
    print(sb)
}