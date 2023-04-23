Module.onRuntimeInitialized = () => { start(); }

// load  image
var g;
var canvas = document.getElementById('mycanvas');
var grille = new Image();
grille.src = "grille.png";
var immutable_zero = new Image();
immutable_zero.src = "immutable_zero.png";
var immutable_one = new Image();
immutable_one.src = "immutable_one.png";
var zero = new Image();
zero.src = "zero.png"
var one = new Image();
one.src = "one.png"

function start() {
    console.log("call start routine");
    g = Module._new_default();
    drawCanvas();
}

window.addEventListener('load', windowLoad);
canvas.addEventListener('click', canvasClick);

function windowLoad() {
    console.log("window load");
    drawCanvas();
}

function canvasClick(event) {
    event.preventDefault();
    console.log("left click at position:", event.offsetX, event.offsetY);
    var nb_rows = Module._nb_rows(g);
    var nb_cols = Module._nb_cols(g);
    var width = canvas.width;
    var height = canvas.height;
    var x_next=width/nb_rows, y_next=height/nb_cols;
    var change = false;
    for(x=0, j=0; x<width; x+=width/nb_rows,x_next+=width/nb_rows, j++){
        for(y=0, i=0; y<height; y+=height/nb_cols,y_next+=height/nb_cols, i++){
            if((x<event.offsetX && event.offsetX<x_next) &&(y<event.offsetY && event.offsetY<y_next)){
                if(Module._get_number(g, i, j) == 1 && !(Module._is_immutable(g, i, j))){
                    Module._play_move(g, i, j, 0);
                    change = true;
                }else if(Module._get_number(g, i, j) == 0 &&!(Module._is_immutable(g, i, j))){
                    Module._play_move(g, i, j, 2);
                    change = true;
                }else {
                    Module._play_move(g, i, j, 1);
                    change = true;
                }
            }
            if(change){
                break;
            }
        }
        if(change){
            break;
        }
    }
    drawCanvas();
}

function drawCanvas() {
    var ctx = canvas.getContext('2d');
    var width = canvas.width;
    var height = canvas.height;
    var nb_rows = Module._nb_rows(g);
    var nb_cols = Module._nb_cols(g);
    ctx.clearRect(0, 0, width, height);

    ctx.save();
    ctx.drawImage(grille, 0 , 0, width, height);
    ctx.strokeStyle = "white" ;
    for (i=0, x=0; i<width; i+=width/nb_rows, x++){
        for(j=0, y=0; j<height; j+=height/nb_cols, y++){
            ctx.strokeRect(i,j,width/nb_rows,height/nb_cols) ;
            if(Module._get_number(g, x, y) == 1 && Module._is_immutable(g, x, y))
                ctx.drawImage(immutable_one, j , i, width/nb_rows, height/nb_cols);
            if(Module._get_number(g, x, y) == 1 && !(Module._is_immutable(g, x, y)))
                ctx.drawImage(one, j , i, width/nb_rows, height/nb_cols);
            if(Module._get_number(g, x, y) == 0 && Module._is_immutable(g, x, y))
                ctx.drawImage(immutable_zero, j , i, width/nb_rows, height/nb_cols);
            if(Module._get_number(g, x, y) == 0 && !(Module._is_immutable(g, x, y)))
                ctx.drawImage(zero, j , i, width/nb_rows, height/nb_cols);
        }
    }
    ctx.restore();
}