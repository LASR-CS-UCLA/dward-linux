import java.util.*;
import javax.swing.*;
import javax.swing.event.*;
import java.awt.event.*;
import java.awt.*;
import java.awt.geom.*;
import java.io.*;

public class TrackingFrame extends JFrame 
    implements ActionListener, WindowListener, 
	       ComponentListener, MouseListener
{
    TrackPanel panel;

    public TrackingFrame(Node n) {
    	super("Tracking window "+n.type+" "+n.ID);
    	this.getContentPane().setLayout(new BorderLayout());
    	JMenuBar my_menubar = new JMenuBar();
	setJMenuBar(my_menubar);
	panel = new TrackPanel(n);
	panel.setBackground(Color.white);
	this.getContentPane().add("Center",panel);
	panel.addMouseListener(this);
    } 
    
    public void repaint()
    {	
	panel.changed = true;
    }

    public void mousePressed(MouseEvent event)
    {
	int x = event.getX();
	int y = event.getY();
	panel.showValues(x,y);    
    }
    
    public void mouseClicked(MouseEvent event)
    {
    }
    
    public void mouseReleased(MouseEvent event)
    {
	panel.hideValues();    
    }
    
    public void mouseEntered(MouseEvent event)
    {
    }
    
    public void mouseExited(MouseEvent event)
    {
    }
    
    public void actionPerformed(ActionEvent evt) 
    {
    }
    
    
    public void windowClosed(WindowEvent e)
    {
	panel.isVisible = false;
	panel.active = false;
    }
    
    public void windowIconified(WindowEvent e)
    {
    }
    
    public void windowActivated(WindowEvent e)
    {
    }
    
    public void windowClosing(WindowEvent e)
    {
	panel.isVisible = false;
	panel.active = false;
    }
    
    public void windowDeactivated(WindowEvent e)
    {
    }
    
    public void windowDeiconified(WindowEvent e)
    {
    }
    
    public void windowOpened(WindowEvent e)
    {
    }
    
    public void componentHidden(ComponentEvent e)
    {
    }
    
    public void componentShown(ComponentEvent e)
    {
    }
    
    public void componentMoved(ComponentEvent e)
    {
    }
    
    public void componentResized(ComponentEvent e)
    {
    }
} 
