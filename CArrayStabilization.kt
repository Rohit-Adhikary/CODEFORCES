
fun main() {
    val n = readLine()!!.toInt()
    val a = readLine()!!.split(" ").map { it.toInt() }.toMutableList()
    a.sort()

    if (n == 2) {
        println(0)
    } else if (n == 3) {
        println(minOf(a[2] - a[0], minOf(a[2] - a[1], a[1] - a[0])))
    } else {
        println(minOf(a[n - 1] - a[0], minOf(a[n - 1] - a[1], a[n - 2] - a[0])))
    }
}
