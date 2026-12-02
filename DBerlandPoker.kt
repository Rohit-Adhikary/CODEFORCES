fun main() {
    val t = readLine()!!.toInt()
    repeat(t) {
        val (n, m, k) = readLine()!!.split(" ").map { it.toInt() }
        val winner = n/k
        if (m <= winner) {
            println(m)
        } else {
            val jokers = m - winner
            val player = k - 1
            var secWinner = 0
            if(jokers % player == 0){
                secWinner = jokers / player
            }else{
                secWinner = jokers / player + 1
            }

            println(winner- secWinner)
        }
    }
}
