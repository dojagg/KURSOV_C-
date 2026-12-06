// Настройки страницы под формат А3 (Альбомная ориентация)
#set page(
  paper: "a3",
  flipped: true,
  margin: (x: 1.5cm, y: 1cm),
)
#set text(font: "Times New Roman", lang: "ru", size: 7.5pt)

// --- СТРОГИЕ ПРОПОРЦИИ ГОСТ (a = 1.5b) ---
#let bw = 75pt // Ширина
#let bh = 50pt // Высота

// --- ГЕОМЕТРИЧЕСКИЕ ПРИМИТИВЫ ---

// Начало / Конец 
#let node-start-end(x, y, label) = {
  place(dx: x - bw/2, dy: y - 12pt, rect(width: bw, height: 24pt, radius: 12pt, stroke: 0.8pt, fill: rgb("ffffff"), align(center + horizon, text(weight: "bold", size: 8pt, label))))
}

// Процесс 
#let node-process(x, y, label) = {
  place(dx: x - bw/2, dy: y - bh/2, rect(width: bw, height: bh, stroke: 0.8pt, fill: rgb("ffffff"), inset: 1pt, align(center + horizon, label)))
}

// Функция (с двойными краями, 10% от ширины = 7.5pt)
#let node-function(x, y, label) = {
  place(dx: x - bw/2, dy: y - bh/2, rect(width: bw, height: bh, stroke: 0.8pt, fill: rgb("ffffff"), inset: 1pt, align(center + horizon, label)))
  place(dx: x - bw/2 + 7.5pt, dy: y - bh/2, line(start: (0pt, 0pt), end: (0pt, bh), stroke: 0.8pt))
  place(dx: x + bw/2 - 7.5pt, dy: y - bh/2, line(start: (0pt, 0pt), end: (0pt, bh), stroke: 0.8pt))
}

// Данные 
#let node-io(x, y, label) = {
  let skew = 10pt
  place(dx: x - bw/2, dy: y - bh/2,
    polygon(fill: rgb("ffffff"), stroke: 0.8pt, (skew, 0pt), (bw, 0pt), (bw - skew, bh), (0pt, bh))
  )
  place(dx: x - bw/2, dy: y - bh/2, rect(width: bw, height: bh, stroke: none, fill: none, inset: 2pt, align(center + horizon, label)))
}

// Условие (Ромб)
#let node-decision(x, y, label) = {
  place(dx: x - bw/2, dy: y - bh/2,
    polygon(fill: rgb("ffffff"), stroke: 0.8pt, (bw/2, 0pt), (bw, bh/2), (bw/2, bh), (0pt, bh/2))
  )
  place(dx: x - bw/2, dy: y - bh/2, rect(width: bw, height: bh, stroke: none, fill: none, inset: 1pt, align(center + horizon, label)))
}

// Текст "Да/Нет"
#let text-label(x, y, label) = { place(dx: x, dy: y, text(size: 7.5pt, weight: "regular", label)) }

// Комментарии
#let comment-bracket-left(x, y, w, h, label, target-x) = {
  place(dx: x - w/2, dy: y - h/2, rect(width: w, height: h, stroke: none, fill: none, align(center + horizon, label)))
  let bx = x + w/2
  place(dx: bx, dy: y - h/2, line(start: (0pt, 0pt), end: (-4pt, 0pt), stroke: 0.8pt))
  place(dx: bx, dy: y + h/2, line(start: (0pt, 0pt), end: (-4pt, 0pt), stroke: 0.8pt))
  place(dx: bx, dy: y - h/2, line(start: (0pt, 0pt), end: (0pt, h), stroke: 0.8pt))
  place(dx: bx, dy: y, line(start: (0pt, 0pt), end: (target-x - bx, 0pt), stroke: (dash: "dotted", thickness: 0.8pt)))
}

#let comment-right(x, y, w, h, label, target-x) = {
  place(dx: x - w/2, dy: y - h/2, rect(width: w, height: h, stroke: none, fill: none, align(left + horizon, label)))
  place(dx: x - w/2, dy: y - h/2, line(start: (0pt, 0pt), end: (4pt, 0pt), stroke: 0.8pt))
  place(dx: x - w/2, dy: y + h/2, line(start: (0pt, 0pt), end: (4pt, 0pt), stroke: 0.8pt))
  place(dx: x - w/2, dy: y - h/2, line(start: (0pt, 0pt), end: (0pt, h), stroke: 0.8pt))
  place(dx: target-x, dy: y, line(start: (0pt, 0pt), end: ((x - w/2) - target-x, 0pt), stroke: (dash: "dotted", thickness: 0.8pt)))
}

// Линии и стрелки
#let arrow-v(x, y-start, y-end) = {
  place(dx: x, dy: y-start, line(start: (0pt, 0pt), end: (0pt, y-end - y-start), stroke: 0.8pt))
  place(dx: x - 3pt, dy: y-end - 4pt, polygon(fill: black, (0pt, 0pt), (6pt, 0pt), (3pt, 4pt)))
}

#let arrow-h(y, x-start, x-end) = {
  place(dx: x-start, dy: y, line(start: (0pt, 0pt), end: (x-end - x-start, 0pt), stroke: 0.8pt))
  if x-start < x-end { place(dx: x-end - 4pt, dy: y - 3pt, polygon(fill: black, (0pt, 0pt), (0pt, 6pt), (4pt, 3pt))) } 
  else { place(dx: x-end, dy: y - 3pt, polygon(fill: black, (4pt, 0pt), (4pt, 6pt), (0pt, 3pt))) }
}

#let line-v(x, y-start, y-end) = { place(dx: x, dy: y-start, line(start: (0pt, 0pt), end: (0pt, y-end - y-start), stroke: 0.8pt)) }
#let line-h(y, x-start, x-end) = { place(dx: x-start, dy: y, line(start: (0pt, 0pt), end: (x-end - x-start, 0pt), stroke: 0.8pt)) }


// --- ОТРИСОВКА БЛОК-СХЕМЫ ---
#align(center)[
  #box(width: 990pt, height: 768pt, stroke: none)[ 
    
    // ==========================================
    // ПЕРВАЯ КОЛОНКА (Иниц. и отбор), X = 175pt
    // ==========================================
    #node-start-end(175pt, 42pt, "Начало")
    #arrow-v(175pt, 54pt, 70pt)

    #node-process(175pt, 95pt, [
      Вх.: const\
      Queue\<Person\*\>\&\
      list
    ])
    #comment-bracket-left(85pt, 95pt, 65pt, 50pt, [list – очередь\ всех членов\ клуба], 137.5pt)
    #arrow-v(175pt, 120pt, 133pt)

    #node-function(175pt, 158pt, [
      outFile.open(\
      "match\_squad.txt")
    ])
    #comment-bracket-left(85pt, 158pt, 65pt, 50pt, [Открытие\ выходного файла\ заявки], 137.5pt)
    #arrow-v(175pt, 183pt, 196pt)

    #node-decision(175pt, 221pt, [
      !outFile.\
      is\_open()?
    ])
    #text-label(182pt, 247pt, "Нет")
    #arrow-v(175pt, 246pt, 259pt)

    #node-function(175pt, 284pt, [
      maxCount =\
      list.getCount()
    ])
    #comment-bracket-left(85pt, 284pt, 65pt, 50pt, [Получение\ числа записей\ в очереди], 137.5pt)
    #arrow-v(175pt, 309pt, 322pt)

    #node-process(175pt, 347pt, [
      healthy = new\
      Player\*\[maxCount\];\
      healthyCount = 0
    ])
    #comment-bracket-left(85pt, 347pt, 65pt, 50pt, [Выделение памяти\ под массив\ здоровых], 137.5pt)
    #arrow-v(175pt, 372pt, 385pt)

    #node-function(175pt, 410pt, [
      cur =\
      list.getBegin()
    ])
    #comment-bracket-left(85pt, 410pt, 65pt, 50pt, [Инициализация\ указателя на\ начало очереди], 137.5pt)
    #arrow-v(175pt, 435pt, 450pt)

    // Цикл отбора (while cur != nullptr)
    #node-decision(175pt, 475pt, [
      cur !=\
      nullptr?
    ])
    
    // Выход из цикла отбора (Нет -> влево по X=25, вверх до Y=15 над Началом -> в Колонку 3)
    #text-label(112pt, 464pt, "Нет")
    #line-h(475pt, 25pt, 137.5pt)
    #line-v(25pt, 15pt, 475pt)
    #line-h(15pt, 25pt, 600pt)
    #arrow-v(600pt, 15pt, 40pt)

    #text-label(182pt, 501pt, "Да")
    #arrow-v(175pt, 500pt, 513pt)

    #node-process(175pt, 538pt, [
      pl = dynamic\_cast\
      \<Player\*\>(cur->data)
    ])
    #comment-bracket-left(85pt, 538pt, 65pt, 50pt, [Приведение\ типа к классу\ Player], 137.5pt)
    #arrow-v(175pt, 563pt, 576pt)

    #node-decision(175pt, 601pt, [
      #text(size: 6.5pt)[
        pl != nullptr\
        \&\& !pl->\
        getIsInjured()?
      ]
    ])
    #text-label(182pt, 627pt, "Да")
    #arrow-v(175pt, 626pt, 639pt)

    // Ветвь Нет (обход справа по X=230)
    #text-label(215pt, 590pt, "Нет")
    #line-h(601pt, 212.5pt, 230pt)
    #line-v(230pt, 601pt, 696pt)
    #arrow-h(696pt, 230pt, 175pt)

    #node-process(175pt, 664pt, [
      #text(size: 6.5pt)[
        healthy\[\
        healthyCount\] = pl;\
        healthyCount++
      ]
    ])
    #comment-bracket-left(85pt, 664pt, 65pt, 50pt, [Добавление\ здорового игрока\ в массив], 137.5pt)
    #arrow-v(175pt, 689pt, 702pt)

    #node-process(175pt, 727pt, [
      cur = cur->next
    ])
    #comment-bracket-left(85pt, 727pt, 65pt, 50pt, [Переход к\ следующему\ узлу очереди], 137.5pt)

    // Возврат цикла отбора над ромбом (Y = 442pt)
    #line-v(175pt, 752pt, 762pt)
    #line-h(762pt, 175pt, 245pt)
    #line-v(245pt, 762pt, 442pt)
    #arrow-h(442pt, 245pt, 175pt)


    // ==========================================
    // ВТОРАЯ КОЛОНКА (Ошибка и ЕДИНЫЙ КОНЕЦ), X = 350pt
    // ==========================================
    #text-label(220pt, 210pt, "Да")
    #arrow-h(221pt, 212.5pt, 312.5pt)

    #node-io(350pt, 221pt, [
      "Ошибка\
      открытия\
      файла"
    ])
    #comment-right(430pt, 221pt, 65pt, 50pt, [Выброс\ исключения\ runtime\_error], 387.5pt)
    
    #line-v(350pt, 246pt, 720pt)
    #arrow-v(350pt, 720pt, 738pt)

    #node-start-end(350pt, 750pt, "Конец")


    // ==========================================
    // ТРЕТЬЯ КОЛОНКА (Сортировка пузырьком), X = 600pt
    // ==========================================
    #node-process(600pt, 65pt, [
      int i = 0
    ])
    #comment-bracket-left(510pt, 65pt, 65pt, 50pt, [Инициализация\ внешнего цикла\ сортировки], 562.5pt)
    #arrow-v(600pt, 90pt, 110pt)

    #node-decision(600pt, 135pt, [
      i < healthyCount - 1?
    ])

    // Выход из сортировки (Нет -> в Колонку 4)
    #text-label(645pt, 124pt, "Нет")
    #line-h(135pt, 637.5pt, 850pt)
    #arrow-v(850pt, 135pt, 165pt)

    #text-label(607pt, 161pt, "Да")
    #arrow-v(600pt, 160pt, 180pt)

    #node-process(600pt, 205pt, [
      int j = 0
    ])
    #comment-bracket-left(510pt, 205pt, 65pt, 50pt, [Инициализация\ внутреннего\ цикла], 562.5pt)
    #arrow-v(600pt, 230pt, 250pt)

    #node-decision(600pt, 275pt, [
      j \< healthyCount\
      - i - 1?
    ])

    // Выход из внутреннего цикла (Нет -> на увеличение i)
    #text-label(645pt, 264pt, "Нет")
    #line-h(275pt, 637.5pt, 685pt)
    #line-v(685pt, 275pt, 612pt)
    #line-h(612pt, 685pt, 600pt)
    #arrow-v(600pt, 612pt, 625pt)

    #text-label(607pt, 301pt, "Да")
    #arrow-v(600pt, 300pt, 320pt)

    #node-function(600pt, 345pt, [
      r1 = healthy\[j\]->\
      calculateRating();\
      r2 = h\[j+1\]->\
      calculateRating()
    ])
    #comment-bracket-left(510pt, 345pt, 65pt, 50pt, [Вычисление\ рейтингов\ игроков], 562.5pt)
    #arrow-v(600pt, 370pt, 390pt)

    #node-decision(600pt, 415pt, [
      r1 \< r2?
    ])

    // Обход при Нет (справа X=655)
    #text-label(640pt, 404pt, "Нет")
    #line-h(415pt, 637.5pt, 655pt)
    #line-v(655pt, 415pt, 522pt)
    #arrow-h(522pt, 655pt, 600pt)

    #text-label(607pt, 441pt, "Да")
    #arrow-v(600pt, 440pt, 460pt)

    #node-process(600pt, 485pt, [
      Player\* temp =\
      healthy\[j\];\
      swap(j, j + 1)
    ])
    #comment-bracket-left(510pt, 485pt, 65pt, 50pt, [Перестановка\ указателей\ в массиве], 562.5pt)
    #arrow-v(600pt, 510pt, 535pt)

    #node-process(600pt, 560pt, [
      j++
    ])
    #comment-bracket-left(510pt, 560pt, 65pt, 50pt, [Переход к\ следующей паре\ сравнения], 562.5pt)

    // Возврат внутреннего цикла (Y = 240pt)
    #line-v(600pt, 585pt, 598pt)
    #line-h(598pt, 600pt, 668pt)
    #line-v(668pt, 598pt, 240pt)
    #arrow-h(240pt, 668pt, 600pt)

    #node-process(600pt, 650pt, [
      i++
    ])
    #comment-bracket-left(510pt, 650pt, 65pt, 50pt, [Следующий\ проход\ сортировки], 562.5pt)

    // Возврат внешнего цикла (Y = 100pt)
    #line-v(600pt, 675pt, 690pt)
    #line-h(690pt, 600pt, 702pt)
    #line-v(702pt, 690pt, 100pt)
    #arrow-h(100pt, 702pt, 600pt)


    // ==========================================
    // ЧЕТВЕРТАЯ КОЛОНКА (Запись в файл), X = 850pt
    // ==========================================
    #node-io(850pt, 190pt, [
      outFile \<\<\
      "Статус" \<\<\
      "ФИО" \<\< ...
    ])
    #comment-bracket-left(760pt, 190pt, 65pt, 50pt, [Вывод шапки\ таблицы\ в файл], 812.5pt)
    #arrow-v(850pt, 215pt, 230pt)

    #node-process(850pt, 255pt, [
      int i = 0
    ])
    #comment-bracket-left(760pt, 255pt, 65pt, 50pt, [Инициализация\ счетчика записи], 812.5pt)
    #arrow-v(850pt, 280pt, 300pt)

    #node-decision(850pt, 325pt, [
      i \< healthyCount\
      \&\& i \< 18?
    ])

    // Выход из цикла записи (Нет -> к освобождению памяти)
    #text-label(895pt, 314pt, "Нет")
    #line-h(325pt, 887.5pt, 935pt)
    #line-v(935pt, 325pt, 635pt)
    #line-h(635pt, 935pt, 850pt)
    #arrow-v(850pt, 635pt, 647pt)

    #text-label(857pt, 351pt, "Да")
    #arrow-v(850pt, 350pt, 365pt)

    #node-process(850pt, 390pt, [
      status = (i \< 11)\
      ? "Основа"\
      : "Запас"
    ])
    #comment-bracket-left(760pt, 390pt, 65pt, 50pt, [Первые 11 в\ основу, остальные\ в запас], 812.5pt)
    #arrow-v(850pt, 415pt, 430pt)

    #node-function(850pt, 455pt, [
      strcpy\_s(fullName,\
      getSurname());\
      strcat\_s(getName())
    ])
    #comment-bracket-left(760pt, 455pt, 65pt, 50pt, [Формирование\ полного имени\ игрока], 812.5pt)
    #arrow-v(850pt, 480pt, 495pt)

    #node-io(850pt, 520pt, [
      outFile \<\< status\
      \<\< fullName \<\<\
      number \<\< rating
    ])
    #comment-bracket-left(760pt, 520pt, 65pt, 50pt, [Запись данных\ игрока в файл], 812.5pt)
    #arrow-v(850pt, 545pt, 560pt)

    #node-process(850pt, 585pt, [
      i++
    ])
    #comment-bracket-left(760pt, 585pt, 65pt, 50pt, [Переход к\ следующему\ игроку], 812.5pt)

    // Возврат цикла записи (Y = 290pt)
    #line-v(850pt, 610pt, 622pt)
    #line-h(622pt, 850pt, 912pt)
    #line-v(912pt, 622pt, 290pt)
    #arrow-h(290pt, 912pt, 850pt)

    #node-function(850pt, 672pt, [
      delete\[\] healthy;\
      outFile.close()
    ])
    #comment-bracket-left(760pt, 672pt, 65pt, 50pt, [Освобождение\ памяти и закрытие\ файла], 812.5pt)

    // Выход на магистраль слияния Y = 720pt к единому блоку Конец
    #line-v(850pt, 697pt, 720pt)
    #arrow-h(720pt, 850pt, 350pt)

  ]
]