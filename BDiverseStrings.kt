fun main() {
    val t = readLine()!!.toInt()

    repeat(t) {
        var s = readLine()!!
        val n = s.length
        if (n > 26) {
            println("No")
        } else {
            val arr = s.toCharArray()
            arr.sort()
            s = String(arr)

            val x = StringBuilder()

            for (ch in s[0]..(s[0] + n - 1)) {
                x.append(ch)
            }

            if (s == x.toString()) {
                println("Yes")
            } else {
                println("No")
            }
        }
    }
}
