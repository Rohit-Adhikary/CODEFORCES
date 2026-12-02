
fun find_Bracket(s: String): String {
    val x = StringBuilder()
    var st = -1
    var en = -1
    var b = true

    for (i in s.indices) {
        if (s[i] == '[' && b) {
            st = i
            b = false
        } else if (!b && s[i] == ']') {
            en = i
        }
    }

    if (st != -1 && en != -1) {
        for (i in st..en) {
            if (s[i] == ':' || s[i] == '|') {
                x.append(s[i])
            }
        }
        return x.toString()
    } else {
        return "Na"
    }
}

fun find_Colon(s: String): Int {
    val n = s.length
    var st = -1
    var en = -1
    var b = true
    var cnt = 0

    for (i in 0 until n) {
        if (s[i] == ':' && b) {
            st = i
            b = false
        } else if (!b && s[i] == ':') {
            en = i
        }
    }

    if (st != -1 && en != -1) {
        for (i in st + 1 until en) {
            if (s[i] == '|') cnt++
        }
        return cnt + 4
    } else {
        return -1
    }
}

fun main() {
    var s = readLine()!!
    s = find_Bracket(s)

    if (s == "Na") {
        println(-1)
    } else {
        val ans = find_Colon(s)
        println(ans)
    }
}
