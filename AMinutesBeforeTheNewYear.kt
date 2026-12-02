 fun main(){
    val t = readLine()!!.toInt()
    val min = 24 * 60
    repeat(t){
        val(hh, mm) = readLine()!!.split(" ").map{it.toInt()}
        val total_min = hh * 60 + mm
        println( min - total_min)
    }
 }