import java.util.*;
import javax.swing.*;
import javax.swing.event.*;
import java.awt.event.*;
import java.awt.*;
import java.awt.geom.*;
import java.io.*;

public class GraphSummaryFrame extends JFrame 
    implements ActionListener, WindowListener, 
	       ComponentListener, MouseListener
{
    SummaryPanel panel;

    public GraphSummaryFrame(Node n) {
    	super("Summary "+n.type+" "+n.ID);
    	this.getContentPane().setLayout(new BorderLayout());
    	JMenuBar my_menubar = new JMenuBar();
	setJMenuBar(my_menubar);
	panel = new SummaryPanel(n);
	n.spanel = panel;
	panel.setBackground(Color.white);
	this.getContentPane().add("Center",panel);
	panel.addMouseListener(this);
    } 
    
    public void mousePressed(MouseEvent event)
    {
    }
    
    public void mouseClicked(MouseEvent event)
    {
    }
    
    public void mouseReleased(MouseEvent event)
    {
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
    }
    
    public void windowIconified(WindowEvent e)
    {
    }
    
    public void windowActivated(WindowEvent e)
    {
    }
    
    public void windowClosing(WindowEvent e)
    {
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
