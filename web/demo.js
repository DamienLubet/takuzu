Module.onRuntimeInitialized = () => { start(); }

function printGame(g) {
    var text = "";
    var nb_rows = Module._nb_rows(g);
    var nb_cols = Module._nb_cols(g);
    for (var row = 0; row < nb_rows; row++) {
        for (var col = 0; col < nb_cols; col++) {
            var number = Module._get_number(g, row, col);
            var immutable = Module._is_immutable(g, row, col);
            var empty = Module._is_empty(g, row, col);
            // var error = Module._has_error(g, row, col);
            if (empty)
                text += " ";
            else if (immutable && number == 0)
                text += "W";
            else if (immutable && number == 1)
                text += "B";
            else if (number == 0)
                text += "w";
            else if (nummber == 1)
                text += "b";
            else text += "?";
        }
        text += "\n";
    }

    // put this text in <div> element with ID 'result'
    var elm = document.getElementById('result');
    elm.innerHTML = text;
}

function start() {
    console.log("call start routine");
    var g = Module._new_default();
    const LIGHTBULB = 1;
    Module._play_move(g, 0, 0, LIGHTBULB);
    printGame(g);
    Module._delete(g);
}

window.addEventListener('load', windowLoad);
canvas.addEventListener('click', canvasLeftClick);

function windowLoad() {
    console.log("window load");
    drawCanvas();
}


function canvasLeftClick(event) {
    event.preventDefault(); // prevent default context menu to appear...
    // get relative cursor position in canvas
    console.log("left click at position:", event.offsetX, event.offsetY);
    // update position of mario image used by drawCanvas()
    /*dans quel case a-t-on cliqué ?*/

    drawCanvas();
}


function drawCanvas() {
    var canvas = document.getElementById('mycanvas');
    var ctx = canvas.getContext('2d');
    var width = canvas.width;
    var height = canvas.height;

    var merge_width = width;
    var merge_height = height;
    var game_width = width - 2 * merge_width;
    var game_height = height - 2 * merge_height;
    var max_cols_rows = 6;

    ctx.clearRect(0, 0, width, height);
/*
    ctx.save();
    ctx.fillStyle = 'yellow';
    ctx.fillRect(100, 100, 40, 40);
    ctx.setColor(Color.BLUE);
    ctx.drawRect(100, 100, 40, 40);
    ctx.storeRect();
    ctx.restore();*/
    ctx.save();
    ctx.strokeStyle = "white" ;
    for (i=0; i<(width/6)*6; i+=width/6){
        for(j=0; j<(height/6)*6; j+=height/6){
            ctx.strokeRect(i,j,width/6,height/6) ;

        }

	// déplacement origine pour rectangle suivant

    } // fin for
    /*ctx.save();
    ctx.strokeStyle = '#FFFFFF';
    for(int i=0; i<6; i++){
        for(int j=0; j<6; j++){
            ctx.translate(20,20) ;
            ctx.strokeRect(i, j, 100, 100);
        }
    }*/
    // clear canvas

    ctx.restore();

    // draw some lines
    /*
    ctx.save();
    ctx.strokeStyle = 'blue';
    for(int i=0; i<6-1; i++){
        for(int j=0; j<6-1; j++){
            ctx.moveTo(width/i, 0);
            ctx.lineTo(width/i, height);
            ctx.moveTo(0, height/i);
            ctx.lineTo(width, height/i);
            ctx.stroke(); // the stroke will actually paint the current lines
        }
    }
    ctx.restore();*/

    // draw a centered text
    /*
    ctx.save();
    ctx.font = 'bold 20px Arial';
    ctx.fillStyle = 'black';
    ctx.textBaseline = 'middle';
    ctx.textAlign = 'center';
    ctx.fillText("Hello World!", width / 2, height / 2);
    ctx.restore();*/
}


