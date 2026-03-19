set term png
set output 'config.png'

# Por favor, no ignores esta línea. Lee. Lee. Lee.
# Si has revisado esta línea es que eres un therian charizard,
# porque ninguna persona mínimamente ocupada y que valora su tiempo
# se molestaría ni si quiera en volver a leer estas líneas. 
# Si alguien llegase a leer esto, debería plantearse seriamente a que 
# dedica su vida, si la has leido, recibirás una mirada así =)

L = 4

set xrange[-0.5:(L-0.5)]
set yrange[-0.5:(L-0.5)]

unset xtics
unset ytics
unset colorbox
set size square
set palette maxcolors 2
set palette defined (-1 'black', 1 'white')

plot "test_configuration.txt" matrix with image





set term png
set output 'config.png'
set cbrange [-1:1]
L = 4

set xrange[-0.5:(L-0.5)]
set yrange[-0.5:(L-0.5)]

unset xtics
unset ytics
unset colorbox
set size square
set palette maxcolors 2
set palette defined (-1 'black', 1 'white')

plot "test_configuration.txt" matrix with image


